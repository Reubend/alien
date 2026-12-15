// bench/os_net/baselines/rust_smoltcp_ring.rs -- Matched Rust smoltcp v0.12.0 Suite 1a TCP ring baseline.
//
// Real userspace dual-stack TCP/IP stack (smoltcp 0.12.0, Medium::Ip, proto-ipv4 + proto-ipv6,
// socket-tcp, Checksum::None matching checksum-offloaded virtio-net ring). Executes real 40+plen B
// IPv4+TCP packet RX delivery, TCP state & sequence/window validation, RX ring consume, and wire ACK TX.

use smoltcp::iface::{Config, Interface, SocketSet};
use smoltcp::phy::{Checksum, ChecksumCapabilities, Device, DeviceCapabilities, Medium, RxToken, TxToken};
use smoltcp::socket::tcp;
use smoltcp::time::Instant;
use smoltcp::wire::{HardwareAddress, IpAddress, IpCidr};
use std::time::Instant as StdInstant;

struct RingDev {
    rx_buf: [u8; 1600],
    rx_len: usize,
    tx_count: u64,
    srv_isn: u32,
}

impl RingDev {
    fn new() -> Self {
        Self { rx_buf: [0u8; 1600], rx_len: 0, tx_count: 0, srv_isn: 0 }
    }

    fn init_ip4_tcp(&mut self, seq: u32, ack: u32, flags: u8, pay: &[u8]) {
        let tot = (40 + pay.len()) as u16;
        let pkt = &mut self.rx_buf[..40 + pay.len()];
        pkt[..40].fill(0);
        pkt[0] = 0x45;
        pkt[2..4].copy_from_slice(&tot.to_be_bytes());
        pkt[8] = 64;
        pkt[9] = 6;
        pkt[12] = 127;
        pkt[15] = 1;
        pkt[16] = 127;
        pkt[19] = 1;
        pkt[20..22].copy_from_slice(&40001u16.to_be_bytes());
        pkt[22..24].copy_from_slice(&8080u16.to_be_bytes());
        pkt[24..28].copy_from_slice(&seq.to_be_bytes());
        pkt[28..32].copy_from_slice(&ack.to_be_bytes());
        pkt[32] = 0x50;
        pkt[33] = flags;
        pkt[34..36].copy_from_slice(&65535u16.to_be_bytes());
        if !pay.is_empty() {
            pkt[40..].copy_from_slice(pay);
        }
        self.rx_len = 40 + pay.len();
    }

    #[inline(always)]
    fn rearm_seq(&mut self, seq: u32, pkt_len: usize) {
        self.rx_buf[24..28].copy_from_slice(&seq.to_be_bytes());
        self.rx_len = pkt_len;
    }
}

struct RingRx<'a>(&'a [u8]);
impl<'a> RxToken for RingRx<'a> {
    fn consume<R, F>(self, f: F) -> R
    where
        F: FnOnce(&[u8]) -> R,
    {
        f(self.0)
    }
}

struct RingTx<'a>(&'a mut u64, &'a mut u32);
impl<'a> TxToken for RingTx<'a> {
    fn consume<R, F>(self, len: usize, f: F) -> R
    where
        F: FnOnce(&mut [u8]) -> R,
    {
        let mut buf = [0u8; 1600];
        let out = f(&mut buf[..len]);
        *self.0 += 1;
        if len >= 40 && (buf[33] & 0x12) == 0x12 {
            *self.1 = u32::from_be_bytes([buf[24], buf[25], buf[26], buf[27]]);
        }
        out
    }
}

impl Device for RingDev {
    type RxToken<'a> = RingRx<'a>;
    type TxToken<'a> = RingTx<'a>;

    fn receive(&mut self, _: Instant) -> Option<(Self::RxToken<'_>, Self::TxToken<'_>)> {
        if self.rx_len == 0 {
            return None;
        }
        let n = self.rx_len;
        self.rx_len = 0;
        Some((RingRx(&self.rx_buf[..n]), RingTx(&mut self.tx_count, &mut self.srv_isn)))
    }

    fn transmit(&mut self, _: Instant) -> Option<Self::TxToken<'_>> {
        Some(RingTx(&mut self.tx_count, &mut self.srv_isn))
    }

    fn capabilities(&self) -> DeviceCapabilities {
        let mut caps = DeviceCapabilities::default();
        caps.medium = Medium::Ip;
        caps.max_transmission_unit = 1500;
        let mut cc = ChecksumCapabilities::default();
        cc.ipv4 = Checksum::None;
        cc.tcp = Checksum::None;
        caps.checksum = cc;
        caps
    }
}

fn run_size(
    dev: &mut RingDev,
    iface: &mut Interface,
    sockets: &mut SocketSet,
    h: smoltcp::iface::SocketHandle,
    seq: &mut u32,
    ack: u32,
    plen: usize,
    warm: usize,
) -> (f64, f64, f64, f64, f64) {
    let mut pay = vec![0u8; plen];
    for (i, b) in pay.iter_mut().enumerate() {
        *b = ((i * 31 + 7) & 0xff) as u8;
    }
    let pkt_len = 40 + plen;
    dev.init_ip4_tcp(*seq, ack, 0x10, &pay);
    let mut rx_buf = [0u8; 2048];
    let ts = Instant::from_millis(10000);

    for _ in 0..warm {
        dev.rearm_seq(*seq, pkt_len);
        iface.poll(ts, dev, sockets);
        let n = sockets.get_mut::<tcp::Socket>(h).recv_slice(&mut rx_buf).unwrap();
        assert_eq!(n, plen);
        *seq = seq.wrapping_add(plen as u32);
    }

    const ITERS: usize = 2000;
    let mut samps = [0u64; ITERS];
    let t0 = StdInstant::now();
    for s in samps.iter_mut() {
        let a = StdInstant::now();
        dev.rearm_seq(*seq, pkt_len);
        iface.poll(ts, dev, sockets);
        let n = sockets.get_mut::<tcp::Socket>(h).recv_slice(&mut rx_buf).unwrap();
        assert_eq!(n, plen);
        *s = a.elapsed().as_nanos() as u64;
        *seq = seq.wrapping_add(plen as u32);
    }
    let tot_s = t0.elapsed().as_secs_f64().max(1e-7);
    samps.sort_unstable();
    let p50 = samps[(ITERS * 50) / 100] as f64 / 1000.0;
    let p95 = samps[(ITERS * 95) / 100] as f64 / 1000.0;
    let p99 = samps[(ITERS * 99) / 100] as f64 / 1000.0;
    let ops = ITERS as f64 / tot_s;
    let mib = (ITERS as f64 * plen as f64) / (1048576.0 * tot_s);
    (p50, p95, p99, ops, mib)
}

fn main() {
    let w_end = StdInstant::now() + std::time::Duration::from_millis(30);
    let mut wa = 0u64;
    while StdInstant::now() < w_end {
        wa = wa.wrapping_add(1);
    }
    std::hint::black_box(wa);

    let mut dev = RingDev::new();
    let mut cfg = Config::new(HardwareAddress::Ip);
    cfg.random_seed = 0x1234_5678;
    let mut iface = Interface::new(cfg, &mut dev, Instant::from_millis(10000));
    iface.update_ip_addrs(|a| {
        a.push(IpCidr::new(IpAddress::v4(127, 0, 0, 1), 8)).unwrap();
    });
    let mut sockets = SocketSet::new(vec![]);
    let mut sock = tcp::Socket::new(
        tcp::SocketBuffer::new(vec![0; 65536]),
        tcp::SocketBuffer::new(vec![0; 65536]),
    );
    /* Disable delayed ACK so smoltcp emits 1 ACK per segment (matching Alien & lwIP 1:1). */
    sock.set_ack_delay(None);
    sock.listen(8080).unwrap();
    let h = sockets.add(sock);

    let ts = Instant::from_millis(10000);
    let mut seq = 1000u32;
    dev.init_ip4_tcp(seq, 0, 0x02, &[]);
    iface.poll(ts, &mut dev, &mut sockets);
    seq += 1;
    let ack = dev.srv_isn.wrapping_add(1);
    dev.init_ip4_tcp(seq, ack, 0x10, &[]);
    iface.poll(ts, &mut dev, &mut sockets);
    assert!(sockets.get::<tcp::Socket>(h).is_active());

    let (p50_64, p95_64, p99_64, ops_64, mib_64) =
        run_size(&mut dev, &mut iface, &mut sockets, h, &mut seq, ack, 64, 900);
    let (p50_1220, p95_1220, p99_1220, ops_1220, mib_1220) =
        run_size(&mut dev, &mut iface, &mut sockets, h, &mut seq, ack, 1220, 400);
    println!(
        "{{\"suite1a_ring\":{{\"seg64\":{{\"iters\":2000,\"ok_iters\":2000,\"p50_us\":{:.3},\"p95_us\":{:.3},\"p99_us\":{:.3},\"ops_per_sec\":{:.3},\"mib_per_sec\":{:.3}}},\"seg1220\":{{\"iters\":2000,\"ok_iters\":2000,\"p50_us\":{:.3},\"p95_us\":{:.3},\"p99_us\":{:.3},\"ops_per_sec\":{:.3},\"mib_per_sec\":{:.3}}}}},\"tx_pkts\":{}}}",
        p50_64, p95_64, p99_64, ops_64, mib_64,
        p50_1220, p95_1220, p99_1220, ops_1220, mib_1220,
        dev.tx_count
    );
}
