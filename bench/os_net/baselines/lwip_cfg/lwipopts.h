/* Minimal NO_SYS=1 dual-stack IPv4+IPv6 TCP in-process ring config for lwIP STABLE-2_2_0_RELEASE. */
#ifndef ALIEN_LWIPOPTS_H
#define ALIEN_LWIPOPTS_H

#define NO_SYS                          1
#define LWIP_SUPPORT_CUSTOM_PBUF        1
#define SYS_LIGHTWEIGHT_PROT            0
#define LWIP_NETCONN                    0
#define LWIP_SOCKET                     0
#define LWIP_IPV4                       1
#define LWIP_IPV6                       1
#define LWIP_TCP                        1
#define LWIP_UDP                        0
#define LWIP_ICMP                       0
#define LWIP_ICMP6                      1
#define LWIP_ARP                        0
#define LWIP_ETHERNET                   0
#define LWIP_ND6                        0
#define LWIP_IGMP                       0
#define LWIP_DNS                        0
#define LWIP_STATS                      0
#define LWIP_DEBUG                      0

/* Disable software IP/TCP wire checksums (ring/offload mode) so lwIP is not penalized vs parsed-segment rings. */
#define CHECKSUM_GEN_IP                 0
#define CHECKSUM_GEN_TCP                0
#define CHECKSUM_CHECK_IP               0
#define CHECKSUM_CHECK_TCP              0
#define CHECKSUM_GEN_ICMP               0
#define CHECKSUM_CHECK_ICMP             0
#define CHECKSUM_GEN_ICMP6              0
#define CHECKSUM_CHECK_ICMP6            0

#define MEM_ALIGNMENT                   8
#define MEM_SIZE                        (256 * 1024)
#define MEMP_NUM_TCP_PCB                16
#define MEMP_NUM_TCP_PCB_LISTEN         4
#define PBUF_POOL_SIZE                  64
#define PBUF_POOL_BUFSIZE               1600
#define TCP_MSS                         1460
#define TCP_WND                         65535
#define TCP_SND_BUF                     65535
#define TCP_SND_QUEUELEN                128
#define MEMP_NUM_TCP_SEG                128
#define TCP_LISTEN_BACKLOG              1
#define LWIP_WND_SCALE                  0

#endif /* ALIEN_LWIPOPTS_H */
