/* Real UIKit backend. ALIEN_TOUCH_IOS_SHIM deliberately precedes __APPLE__. */
#if defined(ALIEN_TOUCH_IOS_SHIM)
/* The Linux cross-object check deliberately has no Apple or host-libc headers.
 */
int am_uikit_host_ios_shim_object(void) { return 0; }

#elif defined(__APPLE__)
#include "AMUIKitHost.h"
#include "am_uikit_node_map.h"
#include "../core/am_native_service_val.h"
#import <QuartzCore/QuartzCore.h>
#import <UIKit/UIKit.h>
#import <objc/runtime.h>
#include <math.h>

CGAffineTransform am_uikit_build_transform(int32_t txQ4, int32_t tyQ4,
                                           int32_t rotQ4, int32_t scaleQ8) {
  CGFloat tx = (CGFloat)txQ4 / 16.0;
  CGFloat ty = (CGFloat)tyQ4 / 16.0;
  CGFloat rotRad = ((CGFloat)rotQ4 / 16.0) * (CGFloat)(M_PI / 180.0);
  CGFloat sc = (CGFloat)scaleQ8 / 256.0;
  CGAffineTransform t = CGAffineTransformIdentity;
  t = CGAffineTransformTranslate(t, tx, ty);
  t = CGAffineTransformRotate(t, rotRad);
  t = CGAffineTransformScale(t, sc, sc);
  return t;
}

static CGFloat pt(int32_t q4) { return (CGFloat)q4 / 16.0; }
static CGFloat clampFinite(CGFloat x, CGFloat lo, CGFloat hi, CGFloat fallback) {
  if (!isfinite(x))
    return fallback;
  return x < lo ? lo : (x > hi ? hi : x);
}
static int32_t q4(CGFloat x) {
  CGFloat units = x * 16.0;
  if (isnan(units))
    return 0;
  if (!isfinite(units))
    return units > 0 ? INT32_MAX : INT32_MIN;
  return (int32_t)llround(clampFinite(units, (CGFloat)INT32_MIN, (CGFloat)INT32_MAX, 0.0));
}
static UIColor *color(int32_t rgba) {
  static int32_t cacheKeys[64];
  static BOOL cacheValid[64];
  static UIColor *cacheVals[64];
  uint32_t u = (uint32_t)rgba;
  uint32_t slot = (u ^ (u >> 8) ^ (u >> 16) ^ (u >> 24)) & 63U;
  if (cacheValid[slot] && cacheKeys[slot] == rgba)
    return cacheVals[slot];
  UIColor *c = [UIColor colorWithRed:((u >> 24) & 255) / 255.0
                               green:((u >> 16) & 255) / 255.0
                                blue:((u >> 8) & 255) / 255.0
                               alpha:(u & 255) / 255.0];
  cacheKeys[slot] = rgba;
  cacheValid[slot] = YES;
  cacheVals[slot] = c;
  return c;
}
static UIFontWeight weight(int32_t w) {
  if (w >= 800)
    return UIFontWeightHeavy;
  if (w >= 700)
    return UIFontWeightBold;
  if (w >= 600)
    return UIFontWeightSemibold;
  if (w >= 500)
    return UIFontWeightMedium;
  if (w <= 300)
    return UIFontWeightLight;
  return UIFontWeightRegular;
}

@interface AMUIKitNativeFactory : NSObject
@property(nonatomic, copy) AMNativeViewCreateBlock createBlock;
@property(nonatomic, copy) AMNativeViewUpdateBlock updateBlock;
@property(nonatomic, copy) AMNativeViewDestroyBlock destroyBlock;
@end
@implementation AMUIKitNativeFactory
@end

@interface AMUIKitSheetController : UIViewController <UISheetPresentationControllerDelegate>
@property(nonatomic, weak) AMUIKitViewController *hostVC;
@property(nonatomic) uint32_t screenId;
@property(nonatomic) uint32_t viewEpoch;
@property(nonatomic) uint32_t resultingDepth;
@property(nonatomic, strong) UIScrollView *bodyScroll;
@end
@implementation AMUIKitSheetController
- (void)presentationControllerDidAttemptToDismiss:(UIPresentationController *)pc {
  (void)pc;
  AMUIKitViewController *vc = self.hostVC;
  if (vc && vc.alienHost) {
    (void)am_ios_host_send_dismiss_modal(vc.alienHost, self.viewEpoch,
                                         self.resultingDepth, 0);
    [vc dispatchCommittedEffects];
  }
}
@end

@interface AMUIKitNode : NSObject {
@public
  uint32_t _handlers[AM_EV_KIND_MAX_UI + 1];
  uint32_t _epochs[AM_EV_KIND_MAX_UI + 1];
}
@property(nonatomic) uint32_t nodeId;
@property(nonatomic) AmViewKind kind;
@property(nonatomic, strong) UIView *view;
@property(nonatomic, strong) NSMutableArray<AMUIKitNode *> *children;
@property(nonatomic, weak) AMUIKitNode *parent;
@property(nonatomic) NSUInteger nonzeroChildZCount;
@property(nonatomic) int32_t zIndex;
@property(nonatomic, weak) UIScrollView *presentationContent;
@property(nonatomic) CGRect layoutFrame;
@property(nonatomic) BOOL hasAppliedInitialFrame;
@property(nonatomic) BOOL enabled;
@property(nonatomic) int32_t fontSize;
@property(nonatomic) int32_t fontWeight;
@property(nonatomic) uint32_t textRev;
@property(nonatomic) uint32_t localEditRev;
@property(nonatomic) uint32_t lastAppliedTextRev;
@property(nonatomic) uint32_t pendingTextRev;
@property(nonatomic, strong) NSString *pendingText;
@property(nonatomic, strong) UITapGestureRecognizer *tapGesture;
@property(nonatomic, strong) UITapGestureRecognizer *doubleTapGesture;
@property(nonatomic, strong) UIPinchGestureRecognizer *pinchGesture;
@property(nonatomic, strong) UIPanGestureRecognizer *panGesture;
@property(nonatomic, strong) UILongPressGestureRecognizer *longPressGesture;
@property(nonatomic, strong) NSArray<UISwipeGestureRecognizer *> *swipeGestures;
@property(nonatomic, strong) UIRefreshControl *refreshControl;
@property(nonatomic) BOOL desiredRefreshing;
@property(nonatomic) BOOL desiredFocused;
@property(nonatomic) uint32_t a11yTraitsMask;
@property(nonatomic, copy) NSString *imageUri;
@property(nonatomic, copy) NSString *imagePlaceholder;
@property(atomic) uint64_t imageRequestGen;
@property(nonatomic, strong) NSURLSessionDataTask *imageTask;
@property(nonatomic) CGFloat pinchStartScale;
@property(nonatomic) CGAffineTransform pinchStartTransform;
@property(nonatomic) int32_t scaleQ8;
@property(nonatomic) int32_t translateXQ4;
@property(nonatomic) int32_t translateYQ4;
@property(nonatomic) int32_t rotateQ4;
@property(nonatomic) BOOL appTransformAnimating;
@property(nonatomic) uint64_t appTransformGen;
@property(nonatomic) int32_t animDurationMs;
@property(nonatomic) int32_t animCurve;
@property(nonatomic) int32_t sheetDetent;
@property(nonatomic) uint8_t navTransition;
@property(nonatomic) BOOL hasNavTransition;
@property(nonatomic) uint64_t mountGen;
@property(nonatomic) uint64_t bindGen;
@property(nonatomic, copy) NSString *nativeKind;
@property(nonatomic, copy) NSString *nativeConfig;
@property(nonatomic, strong) UIView *nativeHostedView;
@property(nonatomic) BOOL nativeMounted;
@property(nonatomic) uint64_t bindIncarnation;
@property(nonatomic) uint32_t listId;
@property(nonatomic) uint32_t scrollGen;
@property(nonatomic) uint32_t jumpSeq;
@property(nonatomic) uint32_t windowJumpSeq;
@property(nonatomic) BOOL scrollParked;
@property(nonatomic) int64_t logicalBase;
@property(nonatomic) int64_t contentHeight;
@property(nonatomic, copy) NSString *committedText;
@property(nonatomic) BOOL committedChecked;
@property(nonatomic) int64_t committedScrollY;
@property(nonatomic, copy) NSString *chromeRole;
@property(nonatomic, strong) UIVisualEffectView *blurView;
@property(nonatomic) BOOL isIcon;
@property(nonatomic) BOOL hasFgColor;
@property(nonatomic, strong) UIColor *fgColor;
@property(nonatomic) int32_t lastFgRgba;
@property(nonatomic) BOOL hasFgRgba;
@property(nonatomic) int32_t lastBgRgba;
@property(nonatomic) BOOL hasBgRgba;
@property(nonatomic) int32_t lastBorderRgba;
@property(nonatomic) BOOL hasBorderRgba;
@property(nonatomic) int32_t lastBorderWQ4;
@property(nonatomic) BOOL hasBorderWQ4;
@property(nonatomic) int32_t lastRadiusQ4;
@property(nonatomic) BOOL hasRadiusQ4;
@property(nonatomic) int32_t lastOpacityQ8;
@property(nonatomic) BOOL hasOpacityQ8;
@property(nonatomic) BOOL hasFontSize;
@property(nonatomic) BOOL hasFontWeight;
@property(nonatomic) int32_t imageFit;
@property(nonatomic) BOOL hasImageFit;
@property(nonatomic) BOOL chromeTinted;
@end
@implementation AMUIKitNode
@end

/* Enforces host allowlist on every HTTP redirect for remote image fetches. */
@interface AMUIKitViewController (AMImageAllowlist)
- (NSSet<NSString *> *)allowedImageHostSet;
@end

@interface AMAllowlistedImageSessionDelegate : NSObject <NSURLSessionTaskDelegate>
@property(nonatomic, weak) AMUIKitViewController *controller;
@end
@implementation AMAllowlistedImageSessionDelegate
- (void)URLSession:(NSURLSession *)session
              task:(NSURLSessionTask *)task
willPerformHTTPRedirection:(NSHTTPURLResponse *)response
        newRequest:(NSURLRequest *)request
 completionHandler:(void (^)(NSURLRequest * _Nullable))completionHandler {
  (void)session; (void)task; (void)response;
  AMUIKitViewController *vc = self.controller;
  NSURL *u = request.URL;
  NSSet<NSString *> *hosts = [vc allowedImageHostSet];
  NSString *raw = u.absoluteString;
  NSData *ud = raw ? [raw dataUsingEncoding:NSUTF8StringEncoding] : nil;
  BOOL allowed = (vc != nil && u != nil && u.host != nil &&
                  u.port == nil && u.user == nil && u.password == nil &&
                  u.query == nil && u.fragment == nil &&
                  [u.scheme isEqualToString:@"https"] &&
                  ud != nil && am_ios_valid_image_uri(ud.bytes, ud.length) &&
                  hosts != nil && [hosts containsObject:u.host]);
  completionHandler(allowed ? request : nil);
}
@end

/* Static PNG (non-APNG) or JPEG magic check matching Wave 3 sec. A.5.1. */
static BOOL amIsStaticPngOrJpeg(NSData *data) {
  if (!data || data.length < 16) return NO;
  const uint8_t *b = (const uint8_t *)data.bytes;
  NSUInteger n = data.length;
  if (b[0] == 0xFF && b[1] == 0xD8 && b[2] == 0xFF) return YES;
  static const uint8_t pngSig[8] = { 0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A };
  if (memcmp(b, pngSig, 8) != 0) return NO;
  NSUInteger off = 8;
  while (off + 12 <= n) {
    uint32_t clen = ((uint32_t)b[off] << 24) | ((uint32_t)b[off + 1] << 16) |
                    ((uint32_t)b[off + 2] << 8) | (uint32_t)b[off + 3];
    if (memcmp(b + off + 4, "acTL", 4) == 0) return NO;
    if (memcmp(b + off + 4, "IDAT", 4) == 0 || memcmp(b + off + 4, "IEND", 4) == 0) return YES;
    if ((uint64_t)clen + 12ULL > (uint64_t)(n - off)) return NO;
    off += (NSUInteger)clen + 12U;
  }
  return NO;
}

/* Clamp UTF-8 byte buffer length to <= maxBytes without splitting a multi-byte sequence. */
static uint16_t amUtf8ClampedLen(const uint8_t *bytes, NSUInteger len, uint16_t maxBytes) {
  if (!bytes || len == 0) return 0;
  NSUInteger n = MIN(len, (NSUInteger)maxBytes);
  if (n < len) {
    while (n > 0 && (bytes[n] & 0xC0U) == 0x80U) n--;
  }
  return (uint16_t)n;
}

@interface AMUIKitDismissControl : UIButton
@property(nonatomic) uint32_t screenId;
@property(nonatomic) uint32_t viewEpoch;
@property(nonatomic) uint32_t resultingDepth;
@end
@implementation AMUIKitDismissControl
@end

@interface AMUIKitViewController (AMAnimTick)
- (void)onAnimDisplayLink:(CADisplayLink *)link;
@end

@interface AMUIKitDisplayLinkProxy : NSObject
@property(nonatomic, weak) AMUIKitViewController *target;
@end
@implementation AMUIKitDisplayLinkProxy
- (void)onTick:(CADisplayLink *)link {
  AMUIKitViewController *vc = self.target;
  if (vc) {
    [vc onAnimDisplayLink:link];
  } else {
    [link invalidate];
  }
}
@end

@interface AMUIKitViewController () <UITextFieldDelegate, UIScrollViewDelegate> {
@package
  AMUIKitNodeMap _nodes;
  AmAnimEngine _animEngine;
  AmAnimHandle _animSlotHandles[AM_ANIM_MAX_SLOTS];
  uint64_t _animHeroMask;
  AmHeroRect _animHeroFrom[AM_ANIM_MAX_SLOTS];
  AmHeroRect _animHeroTo[AM_ANIM_MAX_SLOTS];
  CFTimeInterval _animLastTs;
}
@property(nonatomic, strong) CADisplayLink *animDisplayLink;
@property(nonatomic) AmIosHost *alienHost;
@property(nonatomic) uint32_t uiProfile;
@property(nonatomic, strong) UIView *rootNodeView;
@property(nonatomic, strong) NSMutableArray *modalViews;
@property(nonatomic, strong) NSMutableArray<NSNumber *> *modalScreenIds;
@property(nonatomic, strong)
    NSMutableArray<AMUIKitSheetController *> *presentedSheets;
@property(nonatomic, strong)
    NSMutableDictionary<NSString *, AMUIKitNativeFactory *> *nativeViewFactories;
@property(nonatomic, strong)
    NSMutableDictionary<NSString *, AMNativeEffectHandlerBlock> *nativeEffectHandlers;
@property(nonatomic, copy) NSSet<NSString *> *allowedImageHostSet;
@property(nonatomic, copy) NSSet<NSString *> *allowedDeepLinkHostSet;
@property(nonatomic) CGFloat keyboardBottomPt;
@property(nonatomic, strong) NSURLSession *imageSession;
@property(nonatomic) uint64_t nextImageReqGen;
@property(nonatomic) uint64_t nextMountGen;
@property(nonatomic) BOOL suppressCallbacks;
@property(nonatomic) BOOL suppressAnimations;
@property(nonatomic) BOOL themeSwitching;
@property(nonatomic) uint32_t scrollSampleSeq;
@property(nonatomic) uint32_t scrollSampleEpoch;
@property(nonatomic) int32_t displayScaleQ4;
/* ui_measure font + NSStringDrawing attribute cache. Keys are packed
 * (fid,fw,fs) NSNumbers (NSCache requires reference-type keys); values are
 * immutable NSDictionary attribute bags that boundingRectWithSize re-uses
 * so every repeated label on a scrolling feed skips the UIFontMetrics
 * scaling + UIFont construction + NSDictionary allocation (w6 hot-path
 * PERF). The cache is flushed on every Dynamic Type content size change
 * (contentSizeCategoryDidChange:) so a user bumping Dynamic Type never
 * sees a stale font. NSCache additionally evicts automatically under
 * memory pressure, so zero unbounded growth on long sessions. */
@property(nonatomic, strong)
    NSCache<NSNumber *, NSDictionary<NSAttributedStringKey, id> *> *measureAttrCache;
@property(nonatomic, strong) NSCache<NSString *, NSNumber *> *measureSizeCache;
@property(nonatomic, strong) NSMutableArray<UIView *> *boxPool;
@property(nonatomic, strong) NSMutableArray<UILabel *> *labelPool;
@property(nonatomic, strong) NSMutableArray<UIImageView *> *imagePool;
@property(nonatomic, strong) UILabel *devErrorHudLabel;
- (int)sendViewportRequestReset:(BOOL)reset;
- (void)retryPendingScrollForNode:(AMUIKitNode *)node;
- (void)dismissPresentation:(AMUIKitDismissControl *)sender;
- (void)stopAnimDisplayLink;
- (void)gestureDoubleTap:(UITapGestureRecognizer *)g;
- (void)gesturePinch:(UIPinchGestureRecognizer *)g;
- (void)gesturePan:(UIPanGestureRecognizer *)g;
- (void)gestureLongPress:(UILongPressGestureRecognizer *)g;
- (void)gestureSwipe:(UISwipeGestureRecognizer *)g;
- (void)refreshTriggered:(UIRefreshControl *)rc;
- (void)keyboardWillChangeFrame:(NSNotification *)n;
- (void)keyboardWillHide:(NSNotification *)n;
@end

static AMUIKitViewController *VC(void *p) {
  NSCAssert([NSThread isMainThread], @"Alien UIKit mutation off main thread");
  return (__bridge AMUIKitViewController *)p;
}
static AMUIKitNode *N(AMUIKitViewController *v, uint32_t i) {
  return v ? node_map_get(&v->_nodes, i) : nil;
}
static char nodeIdKey;
static AMUIKitNode *nodeForView(AMUIKitViewController *vc, UIView *v) {
  NSNumber *key = v ? objc_getAssociatedObject(v, &nodeIdKey) : nil;
  AMUIKitNode *n = key ? N(vc, key.unsignedIntValue) : nil;
  return n.view == v ? n : nil;
}
static void applyFont(AMUIKitViewController *vc, AMUIKitNode *n);
static void applyTextFieldFormProp(AMUIKitNode *n, uint16_t p, int32_t x);
static bool supportsGestureTap(AmViewKind kind) {
  return kind <= AM_VIEW_TEXT || kind == AM_VIEW_IMAGE;
}
static void applyPendingText(AMUIKitViewController *vc, AMUIKitNode *n) {
  if (n.kind != AM_VIEW_TEXT_FIELD || n.pendingText == nil ||
      n.pendingTextRev == 0)
    return;
  UITextField *tf = (UITextField *)n.view;
  /* Preserve active IME marked-text composition; defer replacement until committed. */
  if (tf.markedTextRange != nil) {
    n.committedText = n.pendingText;
    return;
  }
  if (n.pendingTextRev != n.lastAppliedTextRev &&
      n.pendingTextRev > n.localEditRev) {
    BOOL wasSuppressed = vc.suppressCallbacks;
    vc.suppressCallbacks = YES;
    tf.text = n.pendingText;
    vc.suppressCallbacks = wasSuppressed;
    n.lastAppliedTextRev = n.pendingTextRev;
  }
  n.committedText = n.pendingText;
  n.pendingText = nil;
  n.pendingTextRev = 0;
}

static void destroyNativeHostedView(AMUIKitViewController *vc, AMUIKitNode *n) {
  n.mountGen = ++vc.nextMountGen;
  n.bindGen += 1;
  if (n.nativeHostedView) {
    AMUIKitNativeFactory *f = n.nativeKind ? vc.nativeViewFactories[n.nativeKind] : nil;
    UIView *hv = n.nativeHostedView;
    n.nativeHostedView = nil;
    n.nativeMounted = NO;
    if (f && f.destroyBlock) {
      @try { f.destroyBlock(hv); } @catch (NSException *ex) { (void)ex; }
    }
    [hv removeFromSuperview];
  }
}

static void mountNativeHostedViewIfReady(AMUIKitViewController *vc, AMUIKitNode *n) {
  if (n.kind != AM_VIEW_NATIVE || n.nativeMounted || !n.nativeKind.length)
    return;
  n.nativeMounted = YES;
  AMUIKitNativeFactory *f = vc.nativeViewFactories[n.nativeKind];
  if (!f || !f.createBlock)
    return; /* Unregistered kind mounts inert empty UIView placeholder. */
  uint64_t capturedMountGen = n.mountGen;
  uint32_t nodeId = n.nodeId;
  __weak AMUIKitViewController *weakVC = vc;
  AMNativeEventEmitBlock emit = ^(int32_t code, uint32_t arg1, int32_t arg2, NSString *payload) {
    dispatch_block_t fire = ^{
      AMUIKitViewController *strongVC = weakVC;
      if (!strongVC || !strongVC.alienHost) return;
      AMUIKitNode *cur = N(strongVC, nodeId);
      if (!cur || cur.mountGen != capturedMountGen) return;
      uint32_t hd = cur->_handlers[AM_EV_NATIVE_EVENT];
      uint32_t ep = am_ios_host_view_epoch(strongVC.alienHost);
      if (hd == 0) return;
      NSData *d = [(payload ?: @"") dataUsingEncoding:NSUTF8StringEncoding];
      if (!d || d.length > AM_NATIVE_EVENT_STR_MAX) return;
      (void)am_ios_host_send_native_event(strongVC.alienHost, nodeId, hd, ep,
                                          code, arg1, arg2,
                                          (const uint8_t *)d.bytes,
                                          (uint16_t)d.length, 0);
      [strongVC dispatchCommittedEffects];
    };
    if ([NSThread isMainThread]) fire();
    else dispatch_async(dispatch_get_main_queue(), fire);
  };
  UIView *hv = nil;
  @try {
    hv = f.createBlock(n.nativeKind, n.nativeConfig ?: @"", vc, emit);
  } @catch (NSException *ex) {
    (void)ex;
    hv = nil;
  }
  if (hv) {
    hv.frame = n.view.bounds;
    hv.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    [n.view addSubview:hv];
    n.nativeHostedView = hv;
  }
}

static void applyVisualPropsWithCompletion(AMUIKitViewController *vc, AMUIKitNode *n,
                                           void (^changes)(void), BOOL isColorOrAlpha,
                                           void (^completion)(void)) {
  int32_t durMs = n.animDurationMs;
  if (vc.suppressAnimations || vc.themeSwitching ||
      am_ios_host_is_bulk_update(vc.alienHost) ||
      am_ios_host_is_full_reset(vc.alienHost) ||
      !n.hasAppliedInitialFrame || durMs <= 0) {
    changes();
    if (completion) completion();
    return;
  }
  BOOL reduceMotion = UIAccessibilityIsReduceMotionEnabled();
  if (reduceMotion) {
    if (!isColorOrAlpha) {
      changes();
      if (completion) completion();
      return;
    }
    if (durMs > 150) durMs = 150;
  }
  NSTimeInterval dur = (NSTimeInterval)durMs / 1000.0;
  int32_t curve = n.animCurve;
  if (isColorOrAlpha && (curve == AM_ANIM_CURVE_SPRING_SNAPPY ||
                         curve == AM_ANIM_CURVE_SPRING_BOUNCY)) {
    curve = AM_ANIM_CURVE_EASE_IN_OUT;
  }
  UIViewPropertyAnimator *anim;
  if (curve == AM_ANIM_CURVE_SPRING_SNAPPY || curve == AM_ANIM_CURVE_SPRING_BOUNCY) {
    CGFloat zeta = (curve == AM_ANIM_CURVE_SPRING_BOUNCY) ? 0.62 : 0.86;
    CGFloat omega = (CGFloat)(2.0 * M_PI / MAX(0.016, dur));
    UISpringTimingParameters *tp = [[UISpringTimingParameters alloc]
        initWithMass:1.0
           stiffness:omega * omega
             damping:2.0 * zeta * omega
     initialVelocity:CGVectorMake(0, 0)];
    anim = [[UIViewPropertyAnimator alloc] initWithDuration:dur timingParameters:tp];
    [anim addAnimations:changes];
  } else {
    UIViewAnimationCurve c = (curve == AM_ANIM_CURVE_LINEAR)
                                 ? UIViewAnimationCurveLinear
                                 : UIViewAnimationCurveEaseInOut;
    anim = [[UIViewPropertyAnimator alloc] initWithDuration:dur curve:c animations:changes];
  }
  if (completion) {
    [anim addCompletion:^(UIViewAnimatingPosition pos) {
      (void)pos;
      completion();
    }];
  }
  [anim startAnimation];
}

static void applyVisualProps(AMUIKitViewController *vc, AMUIKitNode *n,
                             void (^changes)(void), BOOL isColorOrAlpha) {
  applyVisualPropsWithCompletion(vc, n, changes, isColorOrAlpha, nil);
}

static void applyTransform(AMUIKitViewController *vc, AMUIKitNode *n) {
  CGAffineTransform target = am_uikit_build_transform(
      n.translateXQ4, n.translateYQ4, n.rotateQ4, n.scaleQ8);
  if (n.animDurationMs <= 0 && n.view.layer.animationKeys.count != 0) {
    [n.view.layer removeAnimationForKey:@"transform"];
  }
  if (n.view.layer.animationKeys.count == 0 &&
      CGAffineTransformEqualToTransform(n.view.transform, target)) {
    ++n.appTransformGen;
    n.appTransformAnimating = NO;
    return;
  }
  uint64_t gen = ++n.appTransformGen;
  n.appTransformAnimating = YES;
  __weak AMUIKitNode *wn = n;
  applyVisualPropsWithCompletion(vc, n, ^{ n.view.transform = target; }, NO, ^{
    AMUIKitNode *sn = wn;
    if (sn && sn.appTransformGen == gen) sn.appTransformAnimating = NO;
  });
}

static int ui_reset(void *c) {
  AMUIKitViewController *v = VC(c);
  BOOL wasSuppressed = v.suppressCallbacks;
  v.suppressCallbacks = YES;
  v.suppressAnimations = YES;
  [v stopAnimDisplayLink];
  am_anim_init(&v->_animEngine);
  v->_animHeroMask = 0ULL;
  for (uint32_t s = 0U; s < AM_ANIM_MAX_SLOTS; ++s) {
    v->_animSlotHandles[s] = AM_ANIM_INVALID_HANDLE;
  }
  AMUIKitNode *n;
  for (uint32_t i = 0; (n = node_map_next(&v->_nodes, &i));) {
    if (n.kind == AM_VIEW_NATIVE) destroyNativeHostedView(v, n);
    n.desiredFocused = NO;
    if (n.imageTask) { [n.imageTask cancel]; n.imageTask = nil; }
    n.imageRequestGen = ++v.nextImageReqGen;
    [n.view removeFromSuperview];
  }
  for (AMUIKitSheetController *sc in v.presentedSheets) {
    if (sc.presentingViewController) [sc dismissViewControllerAnimated:NO completion:nil];
  }
  [v.presentedSheets removeAllObjects];
  for (id overlay in v.modalViews) {
    if ([overlay isKindOfClass:UIView.class]) [(UIView *)overlay removeFromSuperview];
  }
  node_map_clear(&v->_nodes);
  [v.modalViews removeAllObjects];
  [v.modalScreenIds removeAllObjects];
  [v.boxPool removeAllObjects];
  [v.labelPool removeAllObjects];
  [v.imagePool removeAllObjects];
  v.rootNodeView = nil;
  v.suppressAnimations = NO;
  v.suppressCallbacks = wasSuppressed;
  return AM_OK;
}
static void resetPooledView(UIView *v) {
  if (v.gestureRecognizers.count > 0) {
    for (UIGestureRecognizer *g in [v.gestureRecognizers copy]) {
      [v removeGestureRecognizer:g];
    }
  }
  if ([v isKindOfClass:UIImageView.class]) ((UIImageView *)v).image = nil;
  if (!CGAffineTransformIsIdentity(v.transform)) v.transform = CGAffineTransformIdentity;
  if (v.alpha != 1.0) v.alpha = 1.0;
  if (v.hidden) v.hidden = NO;
  if (!v.userInteractionEnabled) v.userInteractionEnabled = YES;
  v.backgroundColor = nil;
  if (v.opaque) v.opaque = NO;
  if (v.clipsToBounds) v.clipsToBounds = NO;
  CALayer *ly = v.layer;
  if (ly.animationKeys.count > 0) [ly removeAllAnimations];
  if (ly.backgroundColor != NULL) ly.backgroundColor = NULL;
  BOOL clearedContents = (ly.contents != nil);
  if (clearedContents) ly.contents = nil;
  if (ly.cornerRadius != 0.0) ly.cornerRadius = 0.0;
  if (@available(iOS 13.0, *)) {
    if (ly.cornerCurve != kCACornerCurveCircular) ly.cornerCurve = kCACornerCurveCircular;
  }
  if (ly.borderWidth != 0.0) ly.borderWidth = 0.0;
  if (ly.borderColor != NULL) ly.borderColor = NULL;
  if (ly.shadowOpacity != 0.0f) ly.shadowOpacity = 0.0f;
  if (ly.shadowRadius != 0.0) ly.shadowRadius = 0.0;
  if (!CGSizeEqualToSize(ly.shadowOffset, CGSizeZero)) ly.shadowOffset = CGSizeZero;
  if (ly.zPosition != 0.0) ly.zPosition = 0.0;
  v.isAccessibilityElement = NO;
  v.accessibilityElementsHidden = NO;
  v.accessibilityLabel = nil;
  v.accessibilityHint = nil;
  v.accessibilityValue = nil;
  v.accessibilityIdentifier = nil;
  v.accessibilityTraits = UIAccessibilityTraitNone;
  if (!CGRectEqualToRect(v.frame, CGRectZero)) v.frame = CGRectZero;
  if (clearedContents && ![v isKindOfClass:UIImageView.class] && ![v isKindOfClass:UILabel.class]) {
    [v setNeedsDisplay];
  }
}
static int ui_create(void *c, uint32_t id, AmViewKind k) {
  AMUIKitViewController *vc = VC(c);
  if (!id || N(vc, id))
    return AM_ERR_INVALID;
  if (!node_map_reserve_insert(&vc->_nodes))
    return AM_ERR_OOM;
  UIView *v = nil;
  BOOL needsFont = NO;
  switch (k) {
  case AM_VIEW_TEXT: {
    UILabel *x = vc.labelPool.lastObject;
    if (x) {
      [vc.labelPool removeLastObject];
    } else {
      x = [UILabel new];
    }
    x.numberOfLines = 0;
    x.text = nil;
    x.textColor = UIColor.labelColor;
    x.textAlignment = NSTextAlignmentNatural;
    v = x;
    needsFont = YES;
    break;
  }
  case AM_VIEW_BUTTON: {
    UIButton *btn = [UIButton buttonWithType:UIButtonTypeCustom];
    [btn setTitleColor:UIColor.labelColor forState:UIControlStateNormal];
    [btn setTitleColor:UIColor.tertiaryLabelColor forState:UIControlStateDisabled];
    [btn addTarget:vc
                  action:@selector(buttonTouchDown:)
        forControlEvents:UIControlEventTouchDown];
    [btn addTarget:vc
                  action:@selector(buttonTouchUp:)
        forControlEvents:UIControlEventTouchUpInside |
                         UIControlEventTouchUpOutside |
                         UIControlEventTouchCancel];
    v = btn;
    needsFont = YES;
    break;
  }
  case AM_VIEW_TEXT_FIELD: {
    UITextField *x = [UITextField new];
    x.enabled = NO;
    x.delegate = vc;
    [x addTarget:vc
                  action:@selector(textChanged:)
        forControlEvents:UIControlEventEditingChanged];
    [x addTarget:vc
                  action:@selector(textSubmitted:)
        forControlEvents:UIControlEventEditingDidEndOnExit];
    v = x;
    needsFont = YES;
    break;
  }
  case AM_VIEW_TOGGLE: {
    UISwitch *x = [UISwitch new];
    [x addTarget:vc
                  action:@selector(toggleChanged:)
        forControlEvents:UIControlEventValueChanged];
    v = x;
    break;
  }
  case AM_VIEW_IMAGE: {
    UIImageView *x = vc.imagePool.lastObject;
    if (x) {
      [vc.imagePool removeLastObject];
    } else {
      x = [UIImageView new];
    }
    x.image = nil;
    x.tintColor = nil;
    x.contentMode = UIViewContentModeScaleAspectFit;
    v = x;
    break;
  }
  case AM_VIEW_SCROLL_VIEW:
  case AM_VIEW_LAZY_LIST: {
    UIScrollView *x = [UIScrollView new];
    x.contentInsetAdjustmentBehavior = UIScrollViewContentInsetAdjustmentNever;
    x.delegate = vc;
    v = x;
    break;
  }
  default: {
    UIView *x = vc.boxPool.lastObject;
    if (x) {
      [vc.boxPool removeLastObject];
    } else {
      x = [UIView new];
    }
    v = x;
    break;
  }
  }
  AMUIKitNode *n = [AMUIKitNode new];
  n.nodeId = id;
  n.kind = k;
  n.scrollParked = k == AM_VIEW_LAZY_LIST;
  n.view = v;
  n.enabled = YES;
  n.fontSize = 224;
  n.fontWeight = 400;
  n.scaleQ8 = am_prop_i32_default(AM_PROP_SCALE_Q8);
  n.mountGen = ++vc.nextMountGen;
  n.committedText = @"";
  node_map_add(&vc->_nodes, id, n);
  objc_setAssociatedObject(v, &nodeIdKey, @(id), OBJC_ASSOCIATION_RETAIN_NONATOMIC);
  if (needsFont) {
    applyFont(vc, n);
  }
  return AM_OK;
}
static int ui_destroy(void *c, uint32_t id) {
  AMUIKitViewController *v = VC(c);
  AMUIKitNode *n = N(v, id);
  if (!n)
    return AM_ERR_INVALID;
  if (n.kind == AM_VIEW_NATIVE) destroyNativeHostedView(v, n);
  n.desiredFocused = NO;
  if (n.imageTask) { [n.imageTask cancel]; n.imageTask = nil; }
  n.imageRequestGen = ++v.nextImageReqGen;
  if (n.refreshControl) { [n.refreshControl endRefreshing]; n.refreshControl = nil; }
  if (n.blurView) { [n.blurView removeFromSuperview]; n.blurView = nil; }
  [n.view removeFromSuperview];
  if (v.rootNodeView == n.view) v.rootNodeView = nil;
  objc_setAssociatedObject(n.view, &nodeIdKey, nil, OBJC_ASSOCIATION_ASSIGN);
  if (n.view.subviews.count == 0 && n.chromeRole.length == 0) {
    if (n.kind == AM_VIEW_TEXT && [n.view isKindOfClass:UILabel.class] && v.labelPool.count < 64) {
      resetPooledView(n.view);
      ((UILabel *)n.view).attributedText = nil;
      ((UILabel *)n.view).text = nil;
      [v.labelPool addObject:(UILabel *)n.view];
    } else if (n.kind == AM_VIEW_IMAGE && [n.view isKindOfClass:UIImageView.class] && v.imagePool.count < 64) {
      resetPooledView(n.view);
      ((UIImageView *)n.view).image = nil;
      [v.imagePool addObject:(UIImageView *)n.view];
    } else if ((n.kind == AM_VIEW_BOX || n.kind == AM_VIEW_VSTACK || n.kind == AM_VIEW_HSTACK ||
                n.kind == AM_VIEW_ZSTACK || n.kind == AM_VIEW_SPACER) &&
               [n.view isMemberOfClass:UIView.class] && v.boxPool.count < 64) {
      resetPooledView(n.view);
      [v.boxPool addObject:n.view];
    }
  }
  node_map_erase(&v->_nodes, id);
  return AM_OK;
}
#include "AMUIKitHostChrome.h"

static int ui_root(void *c, uint32_t id) {
  AMUIKitViewController *v = VC(c);
  [v.rootNodeView removeFromSuperview];
  v.rootNodeView = nil;
  if (!id)
    return AM_OK;
  AMUIKitNode *n = N(v, id);
  if (!n)
    return AM_ERR_INVALID;
  v.rootNodeView = n.view;
  [v.view insertSubview:n.view atIndex:0];
  applyFrame(v, n);
  return AM_OK;
}

/* Keep logical indexing separate from UIKit's drawing and hit-test order.
 * Move only the affected view, relative to Alien siblings, never decoration. */
static void ui_place(AMUIKitNode *p, AMUIKitNode *child, NSUInteger at) {
  AMUIKitNode *before = nil, *after = nil;
  if (p.nonzeroChildZCount == 0) {
    if (at > 0)
      before = p.children[at - 1];
    if (at + 1 < p.children.count)
      after = p.children[at + 1];
  }
  for (NSUInteger i = 0; p.nonzeroChildZCount && i < p.children.count; ++i) {
    AMUIKitNode *sibling = p.children[i];
    if (i == at)
      continue;
    int32_t z = sibling.zIndex;
    if (z < child.zIndex || (z == child.zIndex && i < at)) {
      if (!before || z >= before.zIndex)
        before = sibling;
    } else if (!after || z < after.zIndex) {
      after = sibling;
    }
  }
  if (after)
    [p.view insertSubview:child.view belowSubview:after.view];
  else if (before)
    [p.view insertSubview:child.view aboveSubview:before.view];
  else if (child.view.superview != p.view)
    [p.view addSubview:child.view];
}
static int ui_insert(void *c, uint32_t p, uint32_t id, uint32_t at) {
  AMUIKitViewController *v = VC(c);
  AMUIKitNode *a = N(v, p), *b = N(v, id);
  if (!a || !b || at > a.children.count)
    return AM_ERR_INVALID;
  if (!a.children)
    a.children = [NSMutableArray new];
  [a.children insertObject:b atIndex:at];
  b.parent = a;
  if (b.zIndex != 0)
    ++a.nonzeroChildZCount;
  ui_place(a, b, at);
  UIColor *chromeTint = activeTintedChromeColorForNode(b);
  if (chromeTint)
    applyTintedChromeColor(v, b, chromeTint);
  if (b.presentationContent)
    applyFrame(v, b);
  return AM_OK;
}
static int ui_remove(void *c, uint32_t p, uint32_t id) {
  AMUIKitViewController *v = VC(c);
  AMUIKitNode *a = N(v, p), *b = N(v, id);
  if (!a || !b || b.view.superview != a.view)
    return AM_ERR_INVALID;
  [a.children removeObjectIdenticalTo:b];
  if (b.zIndex != 0)
    --a.nonzeroChildZCount;
  BOOL wasInTintedChrome = !isTintedChromeRole(b.chromeRole) && activeTintedChromeColorForNode(a) != nil;
  b.parent = nil;
  [b.view removeFromSuperview];
  if (wasInTintedChrome)
    restoreTintedChromeSubtree(v, b);
  return AM_OK;
}
static int ui_move(void *c, uint32_t p, uint32_t id, uint32_t at) {
  AMUIKitViewController *vc = VC(c);
  AMUIKitNode *a = N(vc, p), *b = N(vc, id);
  if (!a || !b || b.view.superview != a.view || at >= a.children.count)
    return AM_ERR_INVALID;
  if (a.children[at] != b) {
    [a.children removeObjectIdenticalTo:b];
    [a.children insertObject:b atIndex:at];
    ui_place(a, b, at);
  }
  return AM_OK;
}
static int ui_frame(void *c, uint32_t id, int32_t x, int32_t y, int32_t w,
                    int32_t h) {
  AMUIKitViewController *vc = VC(c);
  AMUIKitNode *n = N(vc, id);
  if (!n)
    return AM_ERR_INVALID;
  CGRect next = CGRectMake(pt(x), pt(y), pt(w), pt(h));
  BOOL needsChromeSync = n.blurView != nil ||
      (!n.chromeTinted &&
       ([n.chromeRole isEqualToString:@"chrome:tab_active"] ||
        [n.chromeRole isEqualToString:@"chrome:chip_active"]));
  if (n.hasAppliedInitialFrame && !n.presentationContent && !needsChromeSync &&
      CGRectEqualToRect(n.layoutFrame, next))
    return AM_OK;
  BOOL wasSuppressed = vc.suppressCallbacks;
  vc.suppressCallbacks = YES;
  n.layoutFrame = next;
  applyFrame(vc, n);
  if (n.kind == AM_VIEW_SCROLL_VIEW || n.kind == AM_VIEW_LAZY_LIST) {
    UIScrollView *s = (UIScrollView *)n.view;
    if (s.contentSize.width != s.bounds.size.width)
      s.contentSize = CGSizeMake(s.bounds.size.width, s.contentSize.height);
  }
  vc.suppressCallbacks = wasSuppressed;
  return AM_OK;
}
static int ui_i32(void *c, uint32_t id, uint16_t p, int32_t x) {
  AMUIKitViewController *vc = VC(c);
  AMUIKitNode *n = N(vc, id);
  if (!n)
    return AM_ERR_INVALID;
  UIView *v = n.view;
  switch (p) {
  case AM_PROP_BG_RGBA: {
    if (n.hasBgRgba && n.lastBgRgba == x && v.layer.animationKeys.count == 0)
      break;
    n.lastBgRgba = x;
    n.hasBgRgba = YES;
    if ([n.chromeRole isEqualToString:@"chrome:root"]) {
      applyChromeRootTheme(vc, n, rgbaIsDark(x));
      break;
    }
    if (chromeOwnsBackground(n.chromeRole))
      break;
    UIColor *bg = color(x);
    if (vc.suppressAnimations || vc.themeSwitching ||
        am_ios_host_is_bulk_update(vc.alienHost) ||
        !n.hasAppliedInitialFrame || n.animDurationMs <= 0) {
      v.backgroundColor = bg;
    } else {
      applyVisualProps(vc, n, ^{ v.backgroundColor = bg; }, YES);
    }
    break;
  }
  case AM_PROP_FG_RGBA: {
    if (n.hasFgRgba && n.lastFgRgba == x)
      break;
    n.lastFgRgba = x;
    n.hasFgRgba = YES;
    n.fgColor = color(x);
    n.hasFgColor = YES;
    UIColor *effFg = activeTintedChromeColorForNode(n) ?: n.fgColor;
    if (n.kind == AM_VIEW_TEXT)
      ((UILabel *)v).textColor = effFg;
    else if (n.kind == AM_VIEW_BUTTON)
      [(UIButton *)v setTitleColor:effFg forState:UIControlStateNormal];
    else if (n.kind == AM_VIEW_TEXT_FIELD)
      ((UITextField *)v).textColor = n.fgColor;
    else if (n.kind == AM_VIEW_IMAGE && n.isIcon)
      ((UIImageView *)v).tintColor = effFg;
    break;
  }
  case AM_PROP_FONT_SIZE_Q4:
    if (n.hasFontSize && n.fontSize == x)
      break;
    n.fontSize = x;
    n.hasFontSize = YES;
    applyFont(vc, n);
    break;
  case AM_PROP_FONT_WEIGHT:
    if (n.hasFontWeight && n.fontWeight == x)
      break;
    n.fontWeight = x;
    n.hasFontWeight = YES;
    applyFont(vc, n);
    break;
  case AM_PROP_RADIUS_Q4:
    if (n.hasRadiusQ4 && n.lastRadiusQ4 == x)
      break;
    n.lastRadiusQ4 = x;
    n.hasRadiusQ4 = YES;
    if (![n.chromeRole isEqualToString:@"chrome:tab_active"]) {
      v.layer.cornerRadius = pt(x);
      if (@available(iOS 13.0, *))
        v.layer.cornerCurve = kCACornerCurveContinuous;
    }
    if (n.blurView || !n.chromeTinted)
      syncChromeLayout(vc, n);
    break;
  case AM_PROP_BORDER_W_Q4:
    if (n.hasBorderWQ4 && n.lastBorderWQ4 == x)
      break;
    n.lastBorderWQ4 = x;
    n.hasBorderWQ4 = YES;
    if (!chromeOwnsBorder(n.chromeRole))
      v.layer.borderWidth = pt(x);
    break;
  case AM_PROP_BORDER_RGBA:
    if (n.hasBorderRgba && n.lastBorderRgba == x)
      break;
    n.lastBorderRgba = x;
    n.hasBorderRgba = YES;
    if (!chromeOwnsBorder(n.chromeRole))
      v.layer.borderColor = color(x).CGColor;
    break;
  case AM_PROP_OPACITY_Q8: {
    if (n.hasOpacityQ8 && n.lastOpacityQ8 == x && v.layer.animationKeys.count == 0)
      break;
    n.lastOpacityQ8 = x;
    n.hasOpacityQ8 = YES;
    CGFloat alpha = (CGFloat)x / 255.0;
    if (vc.suppressAnimations || vc.themeSwitching ||
        am_ios_host_is_bulk_update(vc.alienHost) ||
        !n.hasAppliedInitialFrame || n.animDurationMs <= 0) {
      if (v.layer.animationKeys.count != 0 || v.alpha != alpha) v.alpha = alpha;
    } else if (v.layer.animationKeys.count != 0 || v.alpha != alpha) {
      applyVisualProps(vc, n, ^{ v.alpha = alpha; }, YES);
    }
    break;
  }
  case AM_PROP_Z_INDEX:
    if (n.zIndex != x) {
      AMUIKitNode *parent = n.parent;
      if (parent) {
        if (x == 0)
          --parent.nonzeroChildZCount;
        else if (n.zIndex == 0)
          ++parent.nonzeroChildZCount;
      }
      n.zIndex = x;
      if (parent)
        ui_place(parent, n, [parent.children indexOfObjectIdenticalTo:n]);
    }
    break;
  case AM_PROP_CHECKED:
    if (n.kind == AM_VIEW_TOGGLE) {
      n.committedChecked = x != 0;
      AMUIKitViewController *vc = VC(c);
      BOOL wasSuppressed = vc.suppressCallbacks;
      vc.suppressCallbacks = YES;
      [(UISwitch *)v setOn:n.committedChecked animated:NO];
      vc.suppressCallbacks = wasSuppressed;
    }
    break;
  case AM_PROP_ENABLED:
    n.enabled = x != 0;
    if ([v isKindOfClass:UIControl.class])
      ((UIControl *)v).enabled = n.enabled &&
          (n.kind != AM_VIEW_TEXT_FIELD || n->_handlers[AM_EV_TEXT_CHANGE] != 0);
    else
      v.userInteractionEnabled = n.enabled;
    break;
  case AM_PROP_CLIP:
    v.clipsToBounds = ([n.chromeRole isEqualToString:@"chrome:root"] ||
                       [n.chromeRole isEqualToString:@"chrome:nav"] ||
                       [n.chromeRole isEqualToString:@"chrome:tabbar"])
                          ? NO
                          : (x != 0);
    break;
  case AM_PROP_TEXT_REV:
    n.textRev = (uint32_t)x;
    n.pendingTextRev = (uint32_t)x;
    applyPendingText(VC(c), n);
    break;
  case AM_PROP_MAX_LINES:
    if (n.kind == AM_VIEW_TEXT)
      ((UILabel *)v).numberOfLines = x;
    break;
  case AM_PROP_TEXT_ALIGN: {
    NSTextAlignment a = x == 1   ? NSTextAlignmentCenter
                        : x == 2 ? NSTextAlignmentRight
                                 : NSTextAlignmentLeft;
    if (n.kind == AM_VIEW_TEXT)
      ((UILabel *)v).textAlignment = a;
    else if (n.kind == AM_VIEW_TEXT_FIELD)
      ((UITextField *)v).textAlignment = a;
    break;
  }
  case AM_PROP_SCROLL_CONTENT_H:
    if (n.kind == AM_VIEW_SCROLL_VIEW) {
      BOOL wasSuppressed = vc.suppressCallbacks;
      vc.suppressCallbacks = YES;
      n.contentHeight = x;
      ((UIScrollView *)v).contentSize = CGSizeMake(v.bounds.size.width, pt(x));
      vc.suppressCallbacks = wasSuppressed;
    }
    break;
  case AM_PROP_IMAGE_FIT:
    n.imageFit = x;
    n.hasImageFit = YES;
    if (n.kind == AM_VIEW_IMAGE && !n.isIcon) {
      UIImageView *iv = (UIImageView *)v;
      iv.contentMode = (x == 1) ? UIViewContentModeScaleAspectFill
                       : (x == 2) ? UIViewContentModeScaleToFill
                                  : UIViewContentModeScaleAspectFit;
    }
    break;
  case AM_PROP_SCALE_Q8:
    n.scaleQ8 = x;
    applyTransform(vc, n);
    break;
  case AM_PROP_TRANSLATE_X_Q4:
    n.translateXQ4 = x;
    applyTransform(vc, n);
    break;
  case AM_PROP_TRANSLATE_Y_Q4:
    n.translateYQ4 = x;
    applyTransform(vc, n);
    break;
  case AM_PROP_ROTATE_Q4:
    n.rotateQ4 = x;
    applyTransform(vc, n);
    break;
  case AM_PROP_ANIM_DURATION_MS:
    n.animDurationMs = x;
    break;
  case AM_PROP_ANIM_CURVE:
    n.animCurve = x;
    break;
  case AM_PROP_SHEET_DETENT:
    n.sheetDetent = x;
    break;
  case AM_PROP_INPUT_TYPE:
  case AM_PROP_RETURN_KEY:
  case AM_PROP_FOCUSED:
    applyTextFieldFormProp(n, p, x);
    break;
  case AM_PROP_NAV_TRANSITION:
    n.navTransition = (uint8_t)x;
    n.hasNavTransition = YES;
    if (v.superview && [vc.modalViews containsObject:v.superview])
      v.superview.tag = n.navTransition;
    break;
  case AM_PROP_REFRESHING:
    n.desiredRefreshing = (x != 0);
    if (n.refreshControl) {
      if (x != 0) [n.refreshControl beginRefreshing];
      else [n.refreshControl endRefreshing];
    }
    break;
  case AM_PROP_A11Y_TRAITS:
    n.a11yTraitsMask = (uint32_t)x;
    {
      UIAccessibilityTraits traits = v.accessibilityTraits;
      if (x & 1) traits |= UIAccessibilityTraitHeader;
      else traits &= ~UIAccessibilityTraitHeader;
      if (x & 2) traits |= UIAccessibilityTraitSelected;
      else traits &= ~UIAccessibilityTraitSelected;
      v.accessibilityTraits = traits;
      BOOL hidden = (x & 4) != 0;
      v.accessibilityElementsHidden = hidden;
      if (hidden) v.isAccessibilityElement = NO;
    }
    break;
  default:
    break;
  }
  return AM_OK;
}
static NSString *S(const uint8_t *s, uint16_t n) {
  if (!n)
    return @"";
  return [[NSString alloc] initWithBytes:s
                                  length:n
                                encoding:NSUTF8StringEncoding]
             ?: @"";
}
static void loadBundledPlaceholderOffMain(AMUIKitViewController *vc, AMUIKitNode *n,
                                          UIImageView *iv, NSString *phKey) {
  if (!phKey.length || n.isIcon) return;
  UIImage *cached = [photoAssetCache() objectForKey:phKey];
  if (cached) {
    if (!iv.image) iv.image = cached;
    return;
  }
  UIImage *named = [UIImage imageNamed:phKey];
  if (named) {
    NSUInteger cost = (NSUInteger)(named.size.width * named.size.height * named.scale * named.scale * 4.0);
    [photoAssetCache() setObject:named forKey:phKey cost:cost > 0 ? cost : 1];
    if (!iv.image) iv.image = named;
    return;
  }
  NSString *bp = [[NSBundle mainBundle] pathForResource:phKey ofType:@"jpg"];
  if (!bp) bp = [[NSBundle mainBundle] pathForResource:phKey ofType:@"png"];
  if (!bp) return;
  NSString *keyCopy = [phKey copy];
  NSString *pathCopy = [bp copy];
  uint32_t nodeId = n.nodeId;
  uint64_t reqGen = n.imageRequestGen;
  __weak AMUIKitViewController *wvc = vc;
  __weak AMUIKitNode *wn = n;
  [photoDecodeQueue() addOperationWithBlock:^{
    AMUIKitNode *bn = wn;
    if (!wvc || !bn || bn.imageRequestGen != reqGen) return;
    UIImage *ready = [photoAssetCache() objectForKey:keyCopy];
    if (!ready) {
      UIImage *raw = [UIImage imageWithContentsOfFile:pathCopy];
      if (!raw || bn.imageRequestGen != reqGen) return;
      ready = raw;
      if (@available(iOS 15.0, *)) {
        UIImage *prep = [raw imageByPreparingForDisplay];
        if (prep) ready = prep;
      }
      NSUInteger cost = (NSUInteger)(ready.size.width * ready.size.height * ready.scale * ready.scale * 4.0);
      [photoAssetCache() setObject:ready forKey:keyCopy cost:cost > 0 ? cost : 1];
    }
    if (bn.imageRequestGen != reqGen) return;
    dispatch_async(dispatch_get_main_queue(), ^{
      AMUIKitViewController *svc = wvc;
      AMUIKitNode *sn = wn;
      if (!svc || !sn || N(svc, nodeId) != sn || sn.kind != AM_VIEW_IMAGE ||
          sn.imageRequestGen != reqGen) return;
      UIImageView *siv = (UIImageView *)sn.view;
      if (!siv.image && !sn.isIcon && [sn.imagePlaceholder isEqualToString:keyCopy]) {
        siv.image = ready;
      }
    });
  }];
}
static void loadBundledImageOffMain(AMUIKitViewController *vc, AMUIKitNode *n,
                                    UIImageView *iv, NSString *assetKey, BOOL tryNamed) {
  if (n.imageTask) { [n.imageTask cancel]; n.imageTask = nil; }
  uint64_t reqGen = ++vc.nextImageReqGen;
  n.imageRequestGen = reqGen;
  if (assetKey.length == 0) {
    UIImage *ph = n.imagePlaceholder.length ? [photoAssetCache() objectForKey:n.imagePlaceholder] : nil;
    iv.image = ph;
    if (!ph && n.imagePlaceholder.length) loadBundledPlaceholderOffMain(vc, n, iv, n.imagePlaceholder);
    return;
  }
  UIImage *im = [photoAssetCache() objectForKey:assetKey];
  if (im) {
    BOOL imgChanged = (iv.image != im || iv.layer.contents == nil);
    if (imgChanged) iv.image = im;
    if (imgChanged) prefetchBundledPhotoSiblings(assetKey);
    return;
  }
  if (tryNamed) {
    UIImage *named = [UIImage imageNamed:assetKey];
    if (named) {
      NSUInteger cost = (NSUInteger)(named.size.width * named.size.height * named.scale * named.scale * 4.0);
      [photoAssetCache() setObject:named forKey:assetKey cost:cost > 0 ? cost : 1];
      iv.image = named;
      prefetchBundledPhotoSiblings(assetKey);
      return;
    }
  }
  UIImage *ph = n.imagePlaceholder.length ? [photoAssetCache() objectForKey:n.imagePlaceholder] : nil;
  if (iv.image != ph) iv.image = ph;
  if (!ph && n.imagePlaceholder.length) loadBundledPlaceholderOffMain(vc, n, iv, n.imagePlaceholder);
  NSString *bp = [[NSBundle mainBundle] pathForResource:assetKey ofType:@"jpg"];
  if (!bp) bp = [[NSBundle mainBundle] pathForResource:assetKey ofType:@"png"];
  if (!bp) return;
  NSString *keyCopy = [assetKey copy];
  NSString *pathCopy = [bp copy];
  uint32_t nodeId = n.nodeId;
  __weak AMUIKitViewController *wvc = vc;
  __weak AMUIKitNode *wn = n;
  [photoDecodeQueue() addOperationWithBlock:^{
    AMUIKitNode *bn = wn;
    if (!wvc || !bn || bn.imageRequestGen != reqGen) return;
    UIImage *ready = [photoAssetCache() objectForKey:keyCopy];
    if (!ready) {
      UIImage *raw = [UIImage imageWithContentsOfFile:pathCopy];
      if (!raw || bn.imageRequestGen != reqGen) return;
      ready = raw;
      if (@available(iOS 15.0, *)) {
        UIImage *prep = [raw imageByPreparingForDisplay];
        if (prep) ready = prep;
      }
      NSUInteger cost = (NSUInteger)(ready.size.width * ready.size.height * ready.scale * ready.scale * 4.0);
      [photoAssetCache() setObject:ready forKey:keyCopy cost:cost > 0 ? cost : 1];
    }
    if (bn.imageRequestGen != reqGen) return;
    dispatch_async(dispatch_get_main_queue(), ^{
      AMUIKitViewController *svc = wvc;
      AMUIKitNode *sn = wn;
      if (!svc || !sn || N(svc, nodeId) != sn || sn.kind != AM_VIEW_IMAGE ||
          sn.imageRequestGen != reqGen) return;
      ((UIImageView *)sn.view).image = ready;
    });
  }];
  prefetchBundledPhotoSiblings(assetKey);
}
static int ui_str(void *c, uint32_t id, uint16_t p, const uint8_t *s,
                  uint16_t z) {
  AMUIKitViewController *vc = VC(c);
  AMUIKitNode *n = N(vc, id);
  if (!n)
    return AM_ERR_INVALID;
  NSString *x = S(s, z);
  if (p == AM_PROP_TEXT) {
    if (n.kind == AM_VIEW_TEXT) {
      UILabel *lbl = (UILabel *)n.view;
      if (!lbl.text || ![lbl.text isEqualToString:x])
        lbl.text = x;
    } else if (n.kind == AM_VIEW_BUTTON) {
      UIButton *btn = (UIButton *)n.view;
      if (![[btn titleForState:UIControlStateNormal] isEqualToString:x]) {
        [UIView performWithoutAnimation:^{
          [btn setTitle:x forState:UIControlStateNormal];
        }];
      }
    } else if (n.kind == AM_VIEW_TEXT_FIELD) {
      n.pendingText = x;
      applyPendingText(vc, n);
    }
  } else if (p == AM_PROP_PLACEHOLDER && n.kind == AM_VIEW_TEXT_FIELD)
    ((UITextField *)n.view).placeholder = x;
  else if (p == AM_PROP_ASSET_ID && n.kind == AM_VIEW_IMAGE) {
    UIImageView *iv = (UIImageView *)n.view;
    if ([x hasPrefix:@"icon:"]) {
      if (n.imageTask) { [n.imageTask cancel]; n.imageTask = nil; }
      n.imageRequestGen = ++vc.nextImageReqGen;
      n.isIcon = YES;
      NSString *sf = sfSymbolForIcon([x substringFromIndex:5]);
      CGFloat symPt = [n.chromeRole isEqualToString:@"chrome:heart_burst"] ? 68.0 : 20.0;
      UIImageSymbolWeight symW = ([sf hasSuffix:@".fill"] ? UIImageSymbolWeightSemibold
                                                          : UIImageSymbolWeightMedium);
      NSString *sfKey = [NSString stringWithFormat:@"sf:%@:%.0f:%ld", sf, symPt, (long)symW];
      UIImage *tmpl = [photoAssetCache() objectForKey:sfKey];
      if (!tmpl) {
        UIImageSymbolConfiguration *cfg =
            [UIImageSymbolConfiguration configurationWithPointSize:symPt weight:symW];
        UIImage *sym = [UIImage systemImageNamed:sf withConfiguration:cfg];
        tmpl = [sym imageWithRenderingMode:UIImageRenderingModeAlwaysTemplate];
        if (tmpl) [photoAssetCache() setObject:tmpl forKey:sfKey];
      }
      if (iv.image != tmpl || (tmpl != nil && iv.layer.contents == nil)) iv.image = tmpl;
      iv.contentMode = UIViewContentModeScaleAspectFit;
      iv.clipsToBounds = NO;
      UIColor *chromeTint = activeTintedChromeColorForNode(n);
      iv.tintColor = chromeTint ?: (n.hasFgColor ? n.fgColor : UIColor.labelColor);
    } else {
      n.isIcon = NO;
      UIViewContentMode cm = !n.hasImageFit     ? UIViewContentModeScaleAspectFill
                           : (n.imageFit == 1) ? UIViewContentModeScaleAspectFill
                           : (n.imageFit == 2) ? UIViewContentModeScaleToFill
                                               : UIViewContentModeScaleAspectFit;
      if (iv.contentMode != cm) iv.contentMode = cm;
      if (!iv.clipsToBounds) iv.clipsToBounds = YES;
      iv.tintColor = nil;
      loadBundledImageOffMain(vc, n, iv, x, YES);
    }
  } else if (p == AM_PROP_IMAGE_PLACEHOLDER && n.kind == AM_VIEW_IMAGE) {
    n.imagePlaceholder = x;
    UIImageView *iv = (UIImageView *)n.view;
    if (!iv.image && x.length) {
      loadBundledPlaceholderOffMain(vc, n, iv, x);
    }
  } else if (p == AM_PROP_IMAGE_URI && n.kind == AM_VIEW_IMAGE) {
    if (n.imageTask) { [n.imageTask cancel]; n.imageTask = nil; }
    n.imageUri = x;
    if (x.length == 0 && n.isIcon) {
      return AM_OK;
    }
    n.isIcon = NO;
    n.imageRequestGen = ++vc.nextImageReqGen;
    UIImageView *iv = (UIImageView *)n.view;
    iv.tintColor = nil;
    NSData *ud = [x dataUsingEncoding:NSUTF8StringEncoding];
    if (!ud || !am_ios_valid_image_uri(ud.bytes, ud.length)) {
      UIImage *ph = n.imagePlaceholder.length ? [photoAssetCache() objectForKey:n.imagePlaceholder] : nil;
      iv.image = ph;
      if (!ph && n.imagePlaceholder.length) loadBundledPlaceholderOffMain(vc, n, iv, n.imagePlaceholder);
      return AM_OK;
    }
    if ([x hasPrefix:@"bundle://"]) {
      loadBundledImageOffMain(vc, n, iv, [x substringFromIndex:9], NO);
      return AM_OK;
    }
    NSURL *url = [NSURL URLWithString:x];
    if (!url.host || ![url.scheme.lowercaseString isEqualToString:@"https"] ||
        !vc.allowedImageHostSet || ![vc.allowedImageHostSet containsObject:url.host]) {
      UIImage *ph = n.imagePlaceholder.length ? [photoAssetCache() objectForKey:n.imagePlaceholder] : nil;
      iv.image = ph;
      if (!ph && n.imagePlaceholder.length) loadBundledPlaceholderOffMain(vc, n, iv, n.imagePlaceholder);
      return AM_OK;
    }
    UIImage *cached = [photoAssetCache() objectForKey:x];
    if (cached) { iv.image = cached; return AM_OK; }
    if (!vc.imageSession) {
      NSURLSessionConfiguration *sc = [NSURLSessionConfiguration ephemeralSessionConfiguration];
      sc.HTTPCookieAcceptPolicy = NSHTTPCookieAcceptPolicyNever;
      sc.URLCache = nil;
      AMAllowlistedImageSessionDelegate *del = [[AMAllowlistedImageSessionDelegate alloc] init];
      del.controller = vc;
      vc.imageSession = [NSURLSession sessionWithConfiguration:sc delegate:del delegateQueue:nil];
    }
    uint64_t reqGen = n.imageRequestGen;
    uint32_t nodeId = n.nodeId;
    __weak AMUIKitViewController *wvc = vc;
    __weak AMUIKitNode *wn = n;
    NSURLSessionDataTask *task = [vc.imageSession dataTaskWithURL:url
        completionHandler:^(NSData *data, NSURLResponse *resp, NSError *err) {
          if (err || ![resp isKindOfClass:[NSHTTPURLResponse class]] ||
              ((NSHTTPURLResponse *)resp).statusCode != 200) return;
          if (!data || data.length == 0 || data.length > (4U * 1024U * 1024U)) return;
          if (!amIsStaticPngOrJpeg(data)) return;
          UIImage *decoded = [UIImage imageWithData:data];
          if (!decoded || !decoded.CGImage) return;
          size_t pw = CGImageGetWidth(decoded.CGImage);
          size_t ph = CGImageGetHeight(decoded.CGImage);
          if (pw == 0 || ph == 0 || pw > 4096U || ph > 4096U ||
              (uint64_t)pw * (uint64_t)ph > 16777216ULL) return;
          UIImage *ready = decoded;
          if (@available(iOS 15.0, *)) {
            UIImage *prep = [decoded imageByPreparingForDisplay];
            if (prep) ready = prep;
          }
          [photoAssetCache() setObject:ready forKey:x cost:(NSUInteger)(pw * ph * 4U)];
          dispatch_async(dispatch_get_main_queue(), ^{
            AMUIKitViewController *svc = wvc;
            AMUIKitNode *sn = wn;
            if (!svc || !sn || N(svc, nodeId) != sn || sn.kind != AM_VIEW_IMAGE ||
                sn.imageRequestGen != reqGen) return;
            ((UIImageView *)sn.view).image = ready;
          });
        }];
    n.imageTask = task;
    [task resume];
  } else if (p == AM_PROP_A11Y_LABEL)
    n.view.accessibilityLabel = x;
  else if (p == AM_PROP_A11Y_ROLE) {
    if ([x hasPrefix:@"chrome:"]) {
      applyChromeRole(vc, n, x);
    } else {
      clearChromeRole(vc, n);
      UIAccessibilityTraits t = UIAccessibilityTraitNone;
      if ([x isEqualToString:@"button"]) t = UIAccessibilityTraitButton;
      else if ([x isEqualToString:@"image"]) t = UIAccessibilityTraitImage;
      else if ([x isEqualToString:@"header"]) t = UIAccessibilityTraitHeader;
      else if ([x isEqualToString:@"link"]) t = UIAccessibilityTraitLink;
      else if ([x isEqualToString:@"text"]) t = UIAccessibilityTraitStaticText;
      else if ([x isEqualToString:@"progress"] || [x isEqualToString:@"progressbar"])
        t = UIAccessibilityTraitUpdatesFrequently;
      if (n.a11yTraitsMask & 1) t |= UIAccessibilityTraitHeader;
      if (n.a11yTraitsMask & 2) t |= UIAccessibilityTraitSelected;
      n.view.accessibilityTraits = t;
    }
  }
  else if (p == AM_PROP_TEST_ID)
    n.view.accessibilityIdentifier = x;
  else if (p == AM_PROP_NATIVE_KIND && n.kind == AM_VIEW_NATIVE) {
    n.nativeKind = x;
    mountNativeHostedViewIfReady(vc, n);
  } else if (p == AM_PROP_NATIVE_CONFIG && n.kind == AM_VIEW_NATIVE) {
    n.nativeConfig = x;
    if (n.nativeMounted && n.nativeHostedView && n.nativeKind) {
      AMUIKitNativeFactory *f = vc.nativeViewFactories[n.nativeKind];
      if (f && f.updateBlock) {
        @try {
          f.updateBlock(n.nativeHostedView, x);
        } @catch (NSException *ex) {
          (void)ex;
          destroyNativeHostedView(vc, n);
        }
      }
    }
  }
  return AM_OK;
}
static int ui_unset(void *c, uint32_t id, uint16_t p) {
  if (p == AM_PROP_NAV_TRANSITION) {
    AMUIKitViewController *vc = VC(c);
    AMUIKitNode *n = N(vc, id);
    if (!n) return AM_ERR_INVALID;
    n.hasNavTransition = NO;
    n.navTransition = 0;
    if (n.view.superview && [vc.modalViews containsObject:n.view.superview])
      n.view.superview.tag = 2U;
    return AM_OK;
  }
  if (am_profile_prop_i32_admitted(AM_PROFILE_UI_V1, p))
    return ui_i32(c, id, p, am_prop_i32_default(p));
  static const uint8_t e[1] = {0};
  return ui_str(c, id, p, e, 0);
}
static int ui_bind(void *c, uint32_t id, uint8_t ev, uint32_t hd, uint32_t ep,
                   uint64_t incarnation, uint32_t gen, uint32_t jump) {
  AMUIKitViewController *vc = VC(c);
  AMUIKitNode *n = N(vc, id);
  if (!n || ev > AM_EV_KIND_MAX_UI || !am_profile_event_bindable(AM_PROFILE_UI_V1, n.kind, ev))
    return AM_ERR_INVALID;
  if (ev == AM_EV_NATIVE_EVENT && n->_handlers[ev] != hd)
    n.bindGen += 1;
  n->_handlers[ev] = hd;
  n->_epochs[ev] = ep;
  if (ev == AM_EV_SCROLL) {
    n.bindIncarnation = incarnation;
    n.scrollGen = gen;
    n.jumpSeq = jump;
  }
  if (ev == AM_EV_TAP) {
    if (n.kind == AM_VIEW_BUTTON) {
      UIButton *b = (UIButton *)n.view;
      [b removeTarget:vc
                    action:@selector(buttonTap:)
          forControlEvents:UIControlEventTouchUpInside];
      if (hd)
        [b addTarget:vc
                      action:@selector(buttonTap:)
            forControlEvents:UIControlEventTouchUpInside];
    } else if (supportsGestureTap(n.kind)) {
      if (n.tapGesture) {
        [n.view removeGestureRecognizer:n.tapGesture];
        n.tapGesture = nil;
      }
      if (hd) {
        n.tapGesture = [[UITapGestureRecognizer alloc]
            initWithTarget:vc
                    action:@selector(gestureTap:)];
        if (n.doubleTapGesture)
          [n.tapGesture requireGestureRecognizerToFail:n.doubleTapGesture];
        n.view.userInteractionEnabled = n.enabled;
        [n.view addGestureRecognizer:n.tapGesture];
      }
    }
  } else if (ev == AM_EV_DOUBLE_TAP) {
    if (n.doubleTapGesture) {
      [n.view removeGestureRecognizer:n.doubleTapGesture];
      n.doubleTapGesture = nil;
    }
    if (hd) {
      n.doubleTapGesture = [[UITapGestureRecognizer alloc]
          initWithTarget:vc
                  action:@selector(gestureDoubleTap:)];
      n.doubleTapGesture.numberOfTapsRequired = 2;
      if (n.tapGesture)
        [n.tapGesture requireGestureRecognizerToFail:n.doubleTapGesture];
      n.view.userInteractionEnabled = n.enabled;
      [n.view addGestureRecognizer:n.doubleTapGesture];
    }
  } else if (ev == AM_EV_PINCH) {
    if (n.pinchGesture) {
      [n.view removeGestureRecognizer:n.pinchGesture];
      n.pinchGesture = nil;
    }
    if (hd) {
      n.pinchGesture = [[UIPinchGestureRecognizer alloc]
          initWithTarget:vc
                  action:@selector(gesturePinch:)];
      n.view.userInteractionEnabled = n.enabled;
      [n.view addGestureRecognizer:n.pinchGesture];
    }
  } else if (ev == AM_EV_PAN) {
    if (n.panGesture) {
      [n.view removeGestureRecognizer:n.panGesture];
      n.panGesture = nil;
    }
    if (hd) {
      n.panGesture = [[UIPanGestureRecognizer alloc]
          initWithTarget:vc
                  action:@selector(gesturePan:)];
      n.view.userInteractionEnabled = n.enabled;
      [n.view addGestureRecognizer:n.panGesture];
    }
  } else if (ev == AM_EV_LONG_PRESS) {
    if (n.longPressGesture) {
      [n.view removeGestureRecognizer:n.longPressGesture];
      n.longPressGesture = nil;
    }
    if (hd) {
      UILongPressGestureRecognizer *lp = [[UILongPressGestureRecognizer alloc]
          initWithTarget:vc action:@selector(gestureLongPress:)];
      lp.minimumPressDuration = 0.5;
      lp.allowableMovement = 8.0;
      n.longPressGesture = lp;
      n.view.userInteractionEnabled = n.enabled;
      [n.view addGestureRecognizer:lp];
    }
  } else if (ev == AM_EV_SWIPE) {
    for (UISwipeGestureRecognizer *sg in n.swipeGestures) [n.view removeGestureRecognizer:sg];
    n.swipeGestures = nil;
    if (hd) {
      NSMutableArray<UISwipeGestureRecognizer *> *arr = [NSMutableArray arrayWithCapacity:4];
      UISwipeGestureRecognizerDirection dirs[4] = {
        UISwipeGestureRecognizerDirectionLeft, UISwipeGestureRecognizerDirectionRight,
        UISwipeGestureRecognizerDirectionUp, UISwipeGestureRecognizerDirectionDown
      };
      for (int di = 0; di < 4; di++) {
        UISwipeGestureRecognizer *sg = [[UISwipeGestureRecognizer alloc]
            initWithTarget:vc action:@selector(gestureSwipe:)];
        sg.direction = dirs[di];
        [n.view addGestureRecognizer:sg];
        [arr addObject:sg];
      }
      n.swipeGestures = arr;
      n.view.userInteractionEnabled = n.enabled;
    }
  } else if (ev == AM_EV_REFRESH && (n.kind == AM_VIEW_SCROLL_VIEW || n.kind == AM_VIEW_LAZY_LIST)) {
    UIScrollView *sv = (UIScrollView *)n.view;
    if (hd) {
      if (!n.refreshControl) {
        UIRefreshControl *rc = [[UIRefreshControl alloc] init];
        [rc addTarget:vc action:@selector(refreshTriggered:) forControlEvents:UIControlEventValueChanged];
        n.refreshControl = rc;
        sv.refreshControl = rc;
        if (n.desiredRefreshing) [rc beginRefreshing];
      }
    } else if (n.refreshControl) {
      [n.refreshControl endRefreshing];
      sv.refreshControl = nil;
      n.refreshControl = nil;
    }
  }
  if (ev == AM_EV_TEXT_CHANGE && n.kind == AM_VIEW_TEXT_FIELD)
    ((UITextField *)n.view).enabled = n.enabled && hd != 0;
  return AM_OK;
}
static int ui_tap(void *c, uint32_t id, uint32_t hd, uint32_t ep) {
  return ui_bind(c, id, AM_EV_TAP, hd, ep, 0, 0, 0);
}
#include "AMUIKitHostPresent.h"

@implementation AMUIKitViewController
- (instancetype)initWithPolicyMask:(uint32_t)mask {
  return [self initWithProfile:AM_PROFILE_LEGACY_V1 policyMask:mask slabConfig:&AM_SLAB_MAX];
}
- (instancetype)initWithPolicyMask:(uint32_t)mask
                        slabConfig:(const AmSlabConfig *)cfg {
  return [self initWithProfile:AM_PROFILE_LEGACY_V1 policyMask:mask slabConfig:cfg];
}
- (instancetype)initWithProfile:(uint32_t)profile
                     policyMask:(uint32_t)mask
                     slabConfig:(const AmSlabConfig *)cfg {
  if ((self = [super init])) {
    _uiProfile = profile;
    _modalViews = [NSMutableArray new];
    _modalScreenIds = [NSMutableArray new];
    _presentedSheets = [NSMutableArray new];
    _nativeViewFactories = [NSMutableDictionary new];
    _nativeEffectHandlers = [NSMutableDictionary new];
    _displayScaleQ4 = AM_SCALE_Q4_MIN;
    _measureAttrCache = [NSCache new];
    /* Bound the cached (fid,fw,fs) tuples. In practice feeds and chats
     * stay well under a few dozen distinct font variants; this matches
     * the per-view font attachment path and NSCache will also evict
     * automatically under memory pressure. */
    _measureAttrCache.countLimit = 128;
    _measureAttrCache.name = @"com.alien.touch.ui_measure.attrs";
    _measureSizeCache = [NSCache new];
    _measureSizeCache.countLimit = 256;
    _measureSizeCache.name = @"com.alien.touch.ui_measure.sizes";
    _boxPool = [NSMutableArray arrayWithCapacity:64];
    _labelPool = [NSMutableArray arrayWithCapacity:64];
    _imagePool = [NSMutableArray arrayWithCapacity:64];
    AMUIKitOps o = am_uikit_host_ops();
    const AmSlabConfig *effective = (cfg != NULL) ? cfg : &AM_SLAB_MAX;
    _alienHost = am_ios_host_create_with_config_profile(profile, mask, &o,
                                                        (__bridge void *)self, effective);
    [NSNotificationCenter.defaultCenter
        addObserver:self
           selector:@selector(contentSizeCategoryDidChange:)
               name:UIContentSizeCategoryDidChangeNotification
             object:nil];
    [NSNotificationCenter.defaultCenter
        addObserver:self
           selector:@selector(keyboardWillChangeFrame:)
               name:UIKeyboardWillChangeFrameNotification
             object:nil];
    [NSNotificationCenter.defaultCenter
        addObserver:self
           selector:@selector(keyboardWillHide:)
               name:UIKeyboardWillHideNotification
             object:nil];
  }
  return self;
}
- (void)setAllowedImageHosts:(NSArray<NSString *> *)hosts {
  _allowedImageHostSet = hosts ? [NSSet setWithArray:hosts] : nil;
}
- (void)setAllowedDeepLinkHosts:(NSArray<NSString *> *)hosts {
  _allowedDeepLinkHostSet = hosts ? [NSSet setWithArray:hosts] : nil;
}
- (BOOL)handleDeepLinkURL:(NSURL *)url {
  if (!_alienHost || !url || ![url.scheme isEqualToString:@"https"]) return NO;
  if (!_allowedDeepLinkHostSet || !url.host || ![_allowedDeepLinkHostSet containsObject:url.host]) return NO;
  if (url.query != nil || url.fragment != nil || url.port != nil ||
      url.user != nil || url.password != nil) return NO;
  /* Validate raw absoluteString directly so NSURL.path cannot percent-decode or canonicalize (sec. A.5.4). */
  NSString *raw = url.absoluteString;
  if (!raw || ![raw hasPrefix:@"https://"]) return NO;
  NSString *afterScheme = [raw substringFromIndex:8];
  if ([afterScheme rangeOfCharacterFromSet:
          [NSCharacterSet characterSetWithCharactersInString:@"?#%@:\\"]].location != NSNotFound) {
    return NO;
  }
  NSRange slash = [afterScheme rangeOfString:@"/"];
  NSString *rawHost = (slash.location == NSNotFound) ? afterScheme : [afterScheme substringToIndex:slash.location];
  if (![rawHost isEqualToString:url.host] || ![_allowedDeepLinkHostSet containsObject:rawHost]) return NO;
  NSString *rawPath = (slash.location == NSNotFound) ? @"/" : [afterScheme substringFromIndex:slash.location];
  NSData *d = [rawPath dataUsingEncoding:NSUTF8StringEncoding];
  if (!d || d.length > UINT16_MAX || !am_ios_valid_deep_link_route(d.bytes, d.length)) return NO;
  int rc = am_ios_host_enqueue_deep_link(_alienHost, d.bytes, (uint16_t)d.length);
  if (rc != AM_OK) return NO;
  (void)am_ios_host_drain_deep_link(_alienHost, 0);
  [self dispatchCommittedEffects];
  return YES;
}
- (void)registerNativeViewKind:(NSString *)kind
                        create:(AMNativeViewCreateBlock)createBlock
                        update:(AMNativeViewUpdateBlock)updateBlock
                       destroy:(AMNativeViewDestroyBlock)destroyBlock {
  if (!kind.length || !createBlock) return;
  AMUIKitNativeFactory *f = [[AMUIKitNativeFactory alloc] init];
  f.createBlock = createBlock;
  f.updateBlock = updateBlock;
  f.destroyBlock = destroyBlock;
  _nativeViewFactories[kind] = f;
}
- (void)registerNativeEffectService:(NSString *)serviceId
                            handler:(AMNativeEffectHandlerBlock)handler {
  if (!serviceId.length || !handler) return;
  _nativeEffectHandlers[serviceId] = [handler copy];
}
- (void)registerStandardNativeEffects {
  __weak AMUIKitViewController *weakSelf = self;
  [self registerNativeEffectService:@"native.clipboard"
                            handler:^(uint32_t eid, NSString *svc, NSString *body, AMNativeEffectCompleteBlock done) {
    (void)eid; (void)svc;
    NSData *d = [(body ?: @"") dataUsingEncoding:NSUTF8StringEncoding];
    AmNativeServiceArgs args;
    if (!d || am_validate_native_service_json("native.clipboard", d.bytes, d.length, &args) != AM_OK) {
      done(AM_ERR_DISPATCH_FAILED, @"invalid clipboard payload");
      return;
    }
    NSString *txt = [[NSString alloc] initWithBytes:args.text length:args.text_len encoding:NSUTF8StringEncoding];
    UIPasteboard.generalPasteboard.string = txt ?: @"";
    done(AM_OK, @"");
  }];
  [self registerNativeEffectService:@"native.open_url"
                            handler:^(uint32_t eid, NSString *svc, NSString *body, AMNativeEffectCompleteBlock done) {
    (void)eid; (void)svc;
    NSData *d = [(body ?: @"") dataUsingEncoding:NSUTF8StringEncoding];
    AmNativeServiceArgs args;
    if (!d || am_validate_native_service_json("native.open_url", d.bytes, d.length, &args) != AM_OK) {
      done(AM_ERR_DISPATCH_FAILED, @"invalid url payload");
      return;
    }
    NSString *us = [[NSString alloc] initWithBytes:args.url length:args.url_len encoding:NSUTF8StringEncoding];
    NSURL *u = us ? [NSURL URLWithString:us] : nil;
    if (!u) { done(AM_ERR_DISPATCH_FAILED, @"bad url"); return; }
    [UIApplication.sharedApplication openURL:u options:@{} completionHandler:^(BOOL ok) {
      done(ok ? AM_OK : AM_ERR_UNAVAILABLE, @"");
    }];
  }];
  [self registerNativeEffectService:@"native.share"
                            handler:^(uint32_t eid, NSString *svc, NSString *body, AMNativeEffectCompleteBlock done) {
    (void)eid; (void)svc;
    AMUIKitViewController *strongSelf = weakSelf;
    NSData *d = [(body ?: @"") dataUsingEncoding:NSUTF8StringEncoding];
    AmNativeServiceArgs args;
    if (!strongSelf || !d || am_validate_native_service_json("native.share", d.bytes, d.length, &args) != AM_OK) {
      done(AM_ERR_DISPATCH_FAILED, @"invalid share payload");
      return;
    }
    NSMutableArray *items = [NSMutableArray new];
    if (args.has_text) {
      NSString *t = [[NSString alloc] initWithBytes:args.text length:args.text_len encoding:NSUTF8StringEncoding];
      if (t) [items addObject:t];
    }
    if (args.has_url) {
      NSString *us = [[NSString alloc] initWithBytes:args.url length:args.url_len encoding:NSUTF8StringEncoding];
      NSURL *u = us ? [NSURL URLWithString:us] : nil;
      if (u) [items addObject:u];
    }
    UIActivityViewController *avc = [[UIActivityViewController alloc] initWithActivityItems:items applicationActivities:nil];
    avc.completionWithItemsHandler = ^(UIActivityType at, BOOL completed, NSArray *ri, NSError *err) {
      (void)at; (void)ri; (void)err;
      done(completed ? AM_OK : AM_ERR_CANCELLED, @"");
    };
    UIPopoverPresentationController *pop = avc.popoverPresentationController;
    if (pop && strongSelf.view) {
      pop.sourceView = strongSelf.view;
      pop.sourceRect = CGRectMake(CGRectGetMidX(strongSelf.view.bounds), CGRectGetMidY(strongSelf.view.bounds), 1.0, 1.0);
      pop.permittedArrowDirections = 0;
    }
    [strongSelf presentViewController:avc animated:YES completion:nil];
  }];
}
- (void)dispatchCommittedEffects {
  if (!_alienHost) return;
  const uint8_t *ef = NULL;
  uint32_t len = 0;
  if (am_ios_host_read_effects(_alienHost, &ef, &len) != AM_OK || len <= AM_AMEF_HDR_SIZE)
    return;
  NSData *copy = [NSData dataWithBytes:ef length:len];
  if (am_ios_host_ack_effects(_alienHost) != AM_OK) return;
  const uint8_t *b = (const uint8_t *)copy.bytes;
  uint32_t codeEpoch = am_rd_u32(b + 8);
  uint32_t count = am_rd_u32(b + 12);
  size_t pos = AM_AMEF_HDR_SIZE;
  __weak AMUIKitViewController *weakSelf = self;
  for (uint32_t i = 0; i < count && pos + 8 <= copy.length; ++i) {
    uint32_t eid = am_rd_u32(b + pos);
    uint8_t kind = b[pos + 4];
    uint16_t plen = am_rd_u16(b + pos + 6);
    pos += 8;
    if (pos + plen > copy.length) break;
    if (kind == AM_EFF_NATIVE) {
      const uint8_t *p = b + pos;
      uint16_t lf = 0;
      while (lf < plen && p[lf] != 0x0A) lf++;
      if (lf < plen) {
        NSString *svc = [[NSString alloc] initWithBytes:p length:lf encoding:NSUTF8StringEncoding];
        NSString *body = [[NSString alloc] initWithBytes:p + lf + 1 length:plen - lf - 1 encoding:NSUTF8StringEncoding];
        AMNativeEffectHandlerBlock h = svc ? _nativeEffectHandlers[svc] : nil;
        __block BOOL completed = NO;
        AMNativeEffectCompleteBlock done = ^(int32_t status, NSString *detail) {
          dispatch_block_t reply = ^{
            if (completed) return;
            completed = YES;
            AMUIKitViewController *strongSelf = weakSelf;
            if (!strongSelf || !strongSelf.alienHost) return;
            NSData *dd = [(detail ?: @"") dataUsingEncoding:NSUTF8StringEncoding];
            uint16_t dlen = amUtf8ClampedLen(dd ? (const uint8_t *)dd.bytes : NULL, dd ? dd.length : 0, UINT16_MAX);
            (void)am_ios_host_send_effect_result(strongSelf.alienHost, eid, status, codeEpoch,
                                                 dd ? dd.bytes : NULL, dlen, 0);
          };
          if ([NSThread isMainThread]) reply();
          else dispatch_async(dispatch_get_main_queue(), reply);
        };
        if (h) h(eid, svc, body ?: @"", done);
        else done(AM_ERR_POLICY_DENIED, @"unregistered service");
      }
    }
    pos += plen;
  }
}
- (void)gestureDoubleTap:(UITapGestureRecognizer *)g {
  AMUIKitNode *n = nodeForView(self, g.view);
  if (!n || n.doubleTapGesture != g || !n->_handlers[AM_EV_DOUBLE_TAP]) return;
  CGPoint loc = [g locationInView:n.view];
  (void)am_ios_host_send_double_tap(_alienHost, n.nodeId, n->_handlers[AM_EV_DOUBLE_TAP],
                                    am_ios_host_view_epoch(_alienHost), q4(loc.x), q4(loc.y), 0);
  [self dispatchCommittedEffects];
}
- (void)gesturePinch:(UIPinchGestureRecognizer *)g {
  AMUIKitNode *n = nodeForView(self, g.view);
  if (!n || n.pinchGesture != g || !n->_handlers[AM_EV_PINCH]) return;
  uint32_t phase = AM_GEST_PHASE_CHANGE;
  if (g.state == UIGestureRecognizerStateBegan) {
    phase = AM_GEST_PHASE_BEGIN;
    n.pinchStartScale = clampFinite(g.scale, 0.01, 1000.0, 1.0);
    n.pinchStartTransform = n.view.transform;
  } else if (g.state == UIGestureRecognizerStateEnded) {
    phase = AM_GEST_PHASE_END;
  } else if (g.state == UIGestureRecognizerStateCancelled ||
             g.state == UIGestureRecognizerStateFailed) {
    phase = AM_GEST_PHASE_CANCEL;
  }
  CGFloat startScale = clampFinite(n.pinchStartScale, 0.01, 1000.0, 1.0);
  CGFloat relScale = (phase == AM_GEST_PHASE_BEGIN)
                         ? 1.0
                         : (clampFinite(g.scale, 0.01, 1000.0, startScale) / startScale);
  int32_t scaleQ8 = (int32_t)llround(clampFinite(relScale * 256.0, 16.0, 4096.0, 256.0));
  CGPoint loc = [g locationInView:n.view];
  (void)am_ios_host_send_pinch(_alienHost, n.nodeId, n->_handlers[AM_EV_PINCH],
                               am_ios_host_view_epoch(_alienHost), scaleQ8, q4(loc.x), q4(loc.y), phase, 0);
  [self dispatchCommittedEffects];
}
- (void)gesturePan:(UIPanGestureRecognizer *)g {
  AMUIKitNode *n = nodeForView(self, g.view);
  if (!n || n.panGesture != g || !n->_handlers[AM_EV_PAN]) return;
  uint32_t phase = AM_GEST_PHASE_CHANGE;
  if (g.state == UIGestureRecognizerStateBegan) phase = AM_GEST_PHASE_BEGIN;
  else if (g.state == UIGestureRecognizerStateEnded) phase = AM_GEST_PHASE_END;
  else if (g.state == UIGestureRecognizerStateCancelled ||
           g.state == UIGestureRecognizerStateFailed) phase = AM_GEST_PHASE_CANCEL;
  UIView *parentView = n.view.superview ?: self.view;
  CGPoint tr = (phase == AM_GEST_PHASE_BEGIN) ? CGPointZero : [g translationInView:parentView];
  CGPoint vel = (phase == AM_GEST_PHASE_BEGIN || phase == AM_GEST_PHASE_CANCEL)
                    ? CGPointZero : [g velocityInView:parentView];
  int16_t vx = (int16_t)llround(clampFinite(vel.x, -32767.0, 32767.0, 0.0));
  int16_t vy = (int16_t)llround(clampFinite(vel.y, -32767.0, 32767.0, 0.0));
  (void)am_ios_host_send_pan(_alienHost, n.nodeId, n->_handlers[AM_EV_PAN],
                             am_ios_host_view_epoch(_alienHost), q4(tr.x), q4(tr.y), vx, vy, phase, 0);
  [self dispatchCommittedEffects];
}
- (void)viewDidLoad {
  [super viewDidLoad];
  self.view.backgroundColor = UIColor.systemBackgroundColor;
}
- (UIStatusBarStyle)preferredStatusBarStyle {
  return self.overrideUserInterfaceStyle == UIUserInterfaceStyleDark
             ? UIStatusBarStyleLightContent
             : UIStatusBarStyleDarkContent;
}
#ifndef ALIEN_TOUCH_AOT_ONLY
- (int)loadBytecodeData:(NSData *)d {
  return _alienHost && d.length
             ? am_ios_host_load_bytecode(_alienHost, d.bytes, d.length)
             : AM_ERR_INVALID;
}
#endif
- (int)registerAotModule:(const AmAotVTable *)vtable {
  return _alienHost && vtable
             ? am_ios_host_register_aot(_alienHost, vtable)
             : AM_ERR_INVALID;
}
#if !defined(ALIEN_TOUCH_RELEASE) && !defined(ALIEN_TOUCH_AOT_ONLY)
- (int)hotReloadDiffWithBytecodeData:(NSData *)d {
  if (!_alienHost || !d.length) return AM_ERR_INVALID;
  [CATransaction begin];
  [CATransaction setDisableActions:YES];
  int rc = am_ios_host_hot_reload_diff(_alienHost, d.bytes, d.length, NULL, 0);
  [CATransaction commit];
  if (rc == AM_OK) {
    [self clearDevErrorHud];
    [self dispatchCommittedEffects];
  }
  return rc;
}
- (int)hotReloadLiveWithBytecodeData:(NSData *)d flags:(uint32_t)flags {
  if (!_alienHost || !d.length) return AM_ERR_INVALID;
  AmLiveReloadReport rep;
  [CATransaction begin];
  [CATransaction setDisableActions:YES];
  int rc = am_ios_host_hot_reload_live(_alienHost, d.bytes, d.length, flags, &rep);
  [CATransaction commit];
  if (rc == AM_OK) {
    [self clearDevErrorHud];
    [self dispatchCommittedEffects];
  }
  return rc;
}
- (int)hotReloadDeltaAmdp:(NSData *)amdp
                 baseAmbc:(NSData *)baseAmbc
                    flags:(uint32_t)flags
                  outAmbc:(NSData **)outAmbc {
  if (!_alienHost || !amdp.length || !baseAmbc.length) return AM_ERR_INVALID;
  if (baseAmbc.length > AM_BC_MAX_BYTES || amdp.length > AM_BC_MAX_BYTES) return AM_ERR_INVALID;
  size_t cap = baseAmbc.length + amdp.length * 2U + 4096U;
  if (cap > AM_BC_MAX_BYTES) cap = AM_BC_MAX_BYTES;
  NSMutableData *patched = [NSMutableData dataWithLength:cap];
  if (!patched) return AM_ERR_OOM;
  size_t patchedLen = 0;
  int rc = am_bc_apply_delta(baseAmbc.bytes, baseAmbc.length,
                             amdp.bytes, amdp.length,
                             patched.mutableBytes, cap, &patchedLen);
  if (rc != AM_OK) return rc;
  patched.length = patchedLen;
  rc = [self hotReloadLiveWithBytecodeData:patched flags:flags];
  if (rc == AM_OK && outAmbc != NULL) *outAmbc = [patched copy];
  return rc;
}
- (void)showDevErrorHud:(NSString *)message {
  UILabel *lbl = _devErrorHudLabel;
  if (!lbl) {
    lbl = [[UILabel alloc] initWithFrame:CGRectZero];
    lbl.numberOfLines = 3;
    lbl.font = [UIFont monospacedSystemFontOfSize:11.0 weight:UIFontWeightSemibold];
    lbl.textColor = [UIColor whiteColor];
    lbl.backgroundColor = [UIColor colorWithRed:0.65 green:0.10 blue:0.12 alpha:0.94];
    lbl.layer.cornerRadius = 10.0;
    lbl.layer.masksToBounds = YES;
    lbl.textAlignment = NSTextAlignmentLeft;
    _devErrorHudLabel = lbl;
  }
  if (lbl.superview != self.view) [self.view addSubview:lbl];
  lbl.text = [NSString stringWithFormat:@"  AlienTouch: %@", message ?: @"compile error"];
  CGFloat top = self.view.safeAreaInsets.top + 8.0;
  CGFloat w = MAX(120.0, self.view.bounds.size.width - 24.0);
  lbl.frame = CGRectMake(12.0, top, w, 46.0);
  [self.view bringSubviewToFront:lbl];
}
- (void)clearDevErrorHud {
  if (_devErrorHudLabel) {
    [_devErrorHudLabel removeFromSuperview];
    _devErrorHudLabel = nil;
  }
}
- (int)startGestureTape {
  return _alienHost ? am_ios_host_tape_start(_alienHost) : AM_ERR_INVALID;
}
- (void)stopGestureTape {
  if (_alienHost) (void)am_ios_host_tape_stop(_alienHost);
}
- (uint32_t)gestureTapeCount {
  return _alienHost ? am_ios_host_tape_count(_alienHost) : 0U;
}
- (int)hotReloadReplayTapeWithBytecodeData:(NSData *)d flags:(uint32_t)flags {
  if (!_alienHost || !d.length) return AM_ERR_INVALID;
  AmTapeReplayReport rep;
  int rc = am_ios_host_tape_replay_reload(_alienHost, d.bytes, d.length, flags, &rep);
  if (rc == AM_OK) {
    [self clearDevErrorHud];
    [self dispatchCommittedEffects];
  } else if (rep.failed_turn_idx >= 0) {
    /* The host rolled back; keep the last good UI and name the trapping turn. */
    [self showDevErrorHud:[NSString stringWithFormat:@"gesture replay trapped at turn %d (rc=%d)",
                                                     (int)rep.failed_turn_idx, rc]];
  }
  return rc;
}
#endif
- (void)gestureLongPress:(UILongPressGestureRecognizer *)g {
  if (g.state != UIGestureRecognizerStateBegan) return;
  AMUIKitNode *n = nodeForView(self, g.view);
  if (!n || n.longPressGesture != g || !n->_handlers[AM_EV_LONG_PRESS]) return;
  (void)am_ios_host_send_long_press(_alienHost, n.nodeId, n->_handlers[AM_EV_LONG_PRESS],
                                    am_ios_host_view_epoch(_alienHost), 0);
  [self dispatchCommittedEffects];
}
- (void)gestureSwipe:(UISwipeGestureRecognizer *)g {
  AMUIKitNode *n = nodeForView(self, g.view);
  if (!n || !n->_handlers[AM_EV_SWIPE]) return;
  uint32_t dir = 2;
  int32_t dx = 1024, dy = 0;
  if (g.direction == UISwipeGestureRecognizerDirectionLeft) { dir = 1; dx = -1024; dy = 0; }
  else if (g.direction == UISwipeGestureRecognizerDirectionUp) { dir = 3; dx = 0; dy = -1024; }
  else if (g.direction == UISwipeGestureRecognizerDirectionDown) { dir = 4; dx = 0; dy = 1024; }
  (void)am_ios_host_send_swipe(_alienHost, n.nodeId, n->_handlers[AM_EV_SWIPE],
                               am_ios_host_view_epoch(_alienHost), dx, dir, dy, 120, 0);
  [self dispatchCommittedEffects];
}
- (void)refreshTriggered:(UIRefreshControl *)rc {
  AMUIKitNode *n = nodeForView(self, rc.superview);
  if (!n || n.refreshControl != rc || !n->_handlers[AM_EV_REFRESH]) {
    [rc endRefreshing];
    return;
  }
  (void)am_ios_host_send_refresh(_alienHost, n.nodeId, n->_handlers[AM_EV_REFRESH],
                                 am_ios_host_view_epoch(_alienHost), 1024, 0);
  [self dispatchCommittedEffects];
}
- (void)keyboardWillChangeFrame:(NSNotification *)note {
  NSValue *v = note.userInfo[UIKeyboardFrameEndUserInfoKey];
  if (!v || !self.viewIfLoaded.window) return;
  CGRect endScreen = v.CGRectValue;
  CGRect endLocal = [self.view convertRect:endScreen fromView:nil];
  CGFloat occ = MAX(0.0, self.view.bounds.size.height - endLocal.origin.y);
  BOOL docked = (endLocal.size.width >= self.view.bounds.size.width - 2.0) &&
                (CGRectGetMaxY(endLocal) >= self.view.bounds.size.height - 2.0);
  _keyboardBottomPt = docked ? occ : 0.0;
  (void)[self sendViewportRequestReset:NO];
}
- (void)keyboardWillHide:(NSNotification *)note {
  (void)note;
  _keyboardBottomPt = 0.0;
  (void)[self sendViewportRequestReset:NO];
}
- (void)viewSafeAreaInsetsDidChange {
  [super viewSafeAreaInsetsDidChange];
  (void)[self sendViewportRequestReset:NO];
}
- (int)sendViewportRequestReset:(BOOL)reset {
  NSCAssert([NSThread isMainThread], @"Alien viewport off main thread");
  UIView *view = self.viewIfLoaded;
  if (!_alienHost || !view.window || view.bounds.size.width <= 0)
    return AM_ERR_INVALID;
  _displayScaleQ4 = MAX(AM_SCALE_Q4_MIN, q4(view.traitCollection.displayScale));
  UIEdgeInsets x = view.safeAreaInsets;
  if (_uiProfile == AM_PROFILE_WAVE3_V1) {
    int rc = am_ios_host_send_viewport_insets(
        _alienHost, q4(self.view.bounds.size.width),
        q4(self.view.bounds.size.height), q4(x.top), q4(x.bottom),
        q4(x.left), q4(x.right), q4(_keyboardBottomPt), _displayScaleQ4,
        reset, 0);
    if (rc == AM_OK) (void)am_ios_host_drain_deep_link(_alienHost, 0);
    return rc;
  }
  if (reset)
    return am_ios_host_send_viewport_reset(
        _alienHost, q4(self.view.bounds.size.width),
        q4(self.view.bounds.size.height), q4(x.top), q4(x.bottom), _displayScaleQ4);
  return am_ios_host_send_viewport(
      _alienHost, q4(self.view.bounds.size.width), q4(self.view.bounds.size.height),
      q4(x.top), q4(x.bottom), _displayScaleQ4);
}
- (void)viewDidLayoutSubviews {
  [super viewDidLayoutSubviews];
  int r = [self sendViewportRequestReset:NO];
  if (r != AM_OK && r != AM_ERR_INVALID)
    NSLog(@"Alien viewport: %d", r);
}
- (void)contentSizeCategoryDidChange:(NSNotification *)notification {
  (void)notification;
  NSCAssert([NSThread isMainThread], @"Dynamic Type off main thread");
  /* Dynamic Type changes every scaled font size so the cached attribute
   * bags (which hold the pre-scaled UIFont) must go first. Flushing
   * before applyFont avoids every subsequent ui_measure call feeding a
   * stale bag into NSStringDrawing. */
  [_measureAttrCache removeAllObjects];
  [_measureSizeCache removeAllObjects];
  /* A Dynamic Type event implies the user has moved past any earlier
   * style transition, so clear any stuck themeSwitching latch as a
   * defense in depth against the main-queue async never firing (for
   * example a zombie VC still receiving notifications). The regular
   * dispatch_async path still clears it on the next runloop tick in the
   * common case. */
  _themeSwitching = NO;
  AMUIKitNode *n;
  for (uint32_t i = 0; (n = node_map_next(&_nodes, &i));)
    applyFont(self, n);
  int r = am_ios_host_invalidate_measure_env(_alienHost);
  if (r == AM_OK)
    r = [self sendViewportRequestReset:YES];
  if (r != AM_OK)
    NSLog(@"Alien Dynamic Type reset: %d", r);
}
static BOOL nodeHasAppTransform(AMUIKitNode *n) {
  return n.appTransformAnimating || n.scaleQ8 != 256 ||
         n.translateXQ4 != 0 || n.translateYQ4 != 0 || n.rotateQ4 != 0;
}
- (void)buttonTouchDown:(UIButton *)b {
  AMUIKitNode *n = nodeForView(self, b);
  if (!n) return;
  if (UIAccessibilityIsReduceMotionEnabled()) {
    if (!n.hasOpacityQ8) b.alpha = 0.65;
    return;
  }
  if (nodeHasAppTransform(n)) return;
  [UIView animateWithDuration:0.09 delay:0
                      options:UIViewAnimationOptionCurveEaseOut | UIViewAnimationOptionAllowUserInteraction
                   animations:^{ b.transform = CGAffineTransformMakeScale(0.96, 0.96); }
                   completion:nil];
}
- (void)buttonTouchUp:(UIButton *)b {
  AMUIKitNode *n = nodeForView(self, b);
  if (!n) return;
  if (!n.hasOpacityQ8 && b.alpha != 1.0) b.alpha = 1.0;
  if (UIAccessibilityIsReduceMotionEnabled()) {
    if (!nodeHasAppTransform(n)) b.transform = CGAffineTransformIdentity;
    return;
  }
  if (nodeHasAppTransform(n)) return;
  [UIView animateWithDuration:0.24 delay:0 usingSpringWithDamping:0.72 initialSpringVelocity:0.4
                      options:UIViewAnimationOptionAllowUserInteraction
                   animations:^{ b.transform = CGAffineTransformIdentity; }
                   completion:nil];
}
- (void)buttonTap:(UIButton *)b {
  NSCAssert([NSThread isMainThread], @"Alien tap off main thread");
  AMUIKitNode *n = nodeForView(self, b);
  if (n) {
    (void)am_ios_host_send_tap(_alienHost, n.nodeId, n->_handlers[AM_EV_TAP],
                               am_ios_host_view_epoch(_alienHost), 0);
    [self dispatchCommittedEffects];
  }
}
- (void)gestureTap:(UITapGestureRecognizer *)g {
  NSCAssert([NSThread isMainThread], @"Alien tap off main thread");
  AMUIKitNode *n = nodeForView(self, g.view);
  if (n && n.tapGesture == g && n->_handlers[AM_EV_TAP]) {
    uint32_t tappedId = n.nodeId;
    UIView *tappedView = n.view;
    (void)am_ios_host_send_tap(_alienHost, n.nodeId, n->_handlers[AM_EV_TAP],
                               am_ios_host_view_epoch(_alienHost), 0);
    [self dispatchCommittedEffects];
    AMUIKitNode *after = N(self, tappedId);
    BOOL shouldPop = (after == n && after.view == tappedView &&
                      !UIAccessibilityIsReduceMotionEnabled() && !nodeHasAppTransform(after) &&
                      (after.kind == AM_VIEW_IMAGE ||
                       [after.chromeRole isEqualToString:@"chrome:action_btn"] ||
                       [after.chromeRole isEqualToString:@"chrome:fab"] ||
                       [after.chromeRole isEqualToString:@"chrome:chip"] ||
                       [after.chromeRole isEqualToString:@"chrome:chip_active"] ||
                       [after.chromeRole isEqualToString:@"chrome:tab_active"]));
    if (shouldPop) {
      tappedView.transform = CGAffineTransformMakeScale(0.94, 0.94);
      [UIView animateWithDuration:0.24 delay:0 usingSpringWithDamping:0.65 initialSpringVelocity:0.5
                          options:UIViewAnimationOptionAllowUserInteraction
                       animations:^{ tappedView.transform = CGAffineTransformIdentity; }
                       completion:nil];
    }
  }
}
- (void)toggleChanged:(UISwitch *)s {
  NSCAssert([NSThread isMainThread], @"Alien toggle off main thread");
  if (_suppressCallbacks)
    return;
  AMUIKitNode *n = nodeForView(self, s);
  if (!n)
    return;
  if (n->_handlers[AM_EV_TOGGLE]) {
    (void)am_ios_host_send_toggle(_alienHost, n.nodeId, n->_handlers[AM_EV_TOGGLE],
                                  am_ios_host_view_epoch(_alienHost), s.on, 0);
    [self dispatchCommittedEffects];
  }
  /* The model may decline the toggle without emitting a property patch. */
  if (N(self, n.nodeId) == n && s.on != n.committedChecked) {
    _suppressCallbacks = YES;
    [s setOn:n.committedChecked animated:NO];
    _suppressCallbacks = NO;
  }
}
- (void)textChanged:(UITextField *)f {
  NSCAssert([NSThread isMainThread], @"Alien text edit off main thread");
  if (_suppressCallbacks || f.markedTextRange)
    return;
  AMUIKitNode *n = nodeForView(self, f);
  if (!n || !n->_handlers[AM_EV_TEXT_CHANGE])
    return;
  NSData *d = [(f.text ?: @"") dataUsingEncoding:NSUTF8StringEncoding];
  uint32_t oldRev = n.localEditRev, base = MAX(n.textRev, oldRev);
  if (base >= AM_ROLLOVER_LIMIT - 2U) {
    _suppressCallbacks = YES;
    f.text = n.committedText ?: @"";
    _suppressCallbacks = NO;
    int rc = [self sendViewportRequestReset:YES];
    if (rc != AM_OK)
      NSLog(@"Alien text revision reset: %d", rc);
    return;
  }
  int rc = AM_ERR_INVALID;
  if (d && d.length <= UINT16_MAX &&
      d.length <= AM_EVENT_BUF_MAX_BYTES - AM_AMEV_HDR_SIZE - AM_AMEV_REC_HDR_SIZE) {
    uint32_t rev = (base + 2U) & ~1U;
    n.localEditRev = rev;
    rc = am_ios_host_send_text_change(
        _alienHost, n.nodeId, n->_handlers[AM_EV_TEXT_CHANGE],
        am_ios_host_view_epoch(_alienHost), rev, d.bytes, (uint16_t)d.length, 0);
  }
  if (N(self, n.nodeId) != n)
    return; /* The edit remounted the field, or Pass 2 reset the host. */
  if (rc == AM_OK) {
    /* An accepted edit need not echo TEXT/TEXT_REV in the patch. */
    n.committedText = f.text ?: @"";
    [self dispatchCommittedEffects];
  } else {
    n.localEditRev = oldRev;
    _suppressCallbacks = YES;
    f.text = n.committedText ?: @"";
    _suppressCallbacks = NO;
  }
}
- (void)textSubmitted:(UITextField *)f {
  [self textChanged:f];
}
- (void)sendScrollForNode:(AMUIKitNode *)n logicalY:(int64_t)y {
  UIScrollView *s = (UIScrollView *)n.view;
  int32_t h = q4(s.bounds.size.height);
  if (n.kind == AM_VIEW_LAZY_LIST && (n.scrollParked || h <= 0))
    return;
  uint32_t epoch = am_ios_host_view_epoch(_alienHost);
  if (_scrollSampleEpoch != epoch) {
    _scrollSampleEpoch = epoch;
    _scrollSampleSeq = 0;
  }
  if (_scrollSampleSeq >= AM_ROLLOVER_LIMIT - 1U) {
    (void)[self sendViewportRequestReset:YES];
    return;
  }
  y = am_clamp_i64(y, 0, MAX(INT64_C(0), n.contentHeight - h));
  /* Lazy windows still need scroll samples when there is no app handler. */
  int rc = am_ios_host_send_scroll_provenance(
      _alienHost, n.nodeId, n->_handlers[AM_EV_SCROLL], epoch,
      n.bindIncarnation, n.scrollGen, n.jumpSeq, ++_scrollSampleSeq, y, h, 0, 0);
  if (rc == AM_ERR_BUSY || N(self, n.nodeId) != n)
    return; /* An in-flight patch or reset already controls this view. */
  if (rc == AM_OK) {
    bool pending = false;
    (void)am_ios_host_get_scroll_state(_alienHost, n.nodeId, NULL, NULL, NULL,
                                       NULL, &pending);
    if (!pending && !n.scrollParked) /* A window or jump may have re-anchored. */
      n.committedScrollY = am_clamp_i64(n.logicalBase + q4(s.contentOffset.y), 0,
          MAX(INT64_C(0), n.contentHeight - q4(s.bounds.size.height)));
  } else {
    BOOL wasSuppressed = _suppressCallbacks;
    _suppressCallbacks = YES;
    stopNativeScroll(s);
    [s setContentOffset:physicalOffset(n, s, n.committedScrollY) animated:NO];
    _suppressCallbacks = wasSuppressed;
  }
}
- (void)scrollViewDidScroll:(UIScrollView *)s {
  NSCAssert([NSThread isMainThread], @"Alien scroll off main thread");
  if (_suppressCallbacks)
    return;
  AMUIKitNode *n = nodeForView(self, s);
  if (n)
    [self sendScrollForNode:n logicalY:n.logicalBase + q4(s.contentOffset.y)];
}
- (void)retryPendingScrollForNode:(AMUIKitNode *)n {
  NSCAssert([NSThread isMainThread], @"Alien scroll retry off main thread");
  if (!n || N(self, n.nodeId) != n)
    return;
  int64_t pending = 0;
  bool hasPending = false;
  if (am_ios_host_get_scroll_state(_alienHost, n.nodeId, NULL, NULL, NULL,
                                   &pending, &hasPending) == AM_OK && hasPending)
    [self sendScrollForNode:n logicalY:pending];
}
- (UIScrollView *)primaryScrollView {
  AMUIKitNode *n;
  for (uint32_t i = 0; (n = node_map_next(&_nodes, &i));)
    if ([n.view isKindOfClass:UIScrollView.class])
      return (UIScrollView *)n.view;
  return nil;
}
- (void)dismissPresentation:(AMUIKitDismissControl *)sender {
  NSCAssert([NSThread isMainThread], @"Alien dismissal off main thread");
  uint32_t depth = sender.resultingDepth;
  if (depth < _modalScreenIds.count && depth < _modalViews.count &&
      _modalScreenIds[depth].unsignedIntValue == sender.screenId &&
      [_modalViews[depth] isKindOfClass:UIView.class] &&
      [sender isDescendantOfView:(UIView *)_modalViews[depth]]) {
    (void)am_ios_host_send_dismiss_modal(_alienHost, am_ios_host_view_epoch(_alienHost), depth, 0);
    [self dispatchCommittedEffects];
  }
}
#include "AMUIKitHostAnim.h"
- (void)dealloc {
  [self stopAnimDisplayLink];
  [NSNotificationCenter.defaultCenter removeObserver:self];
  [_imageSession invalidateAndCancel];
  if (_alienHost)
    am_ios_host_destroy(_alienHost);
  node_map_dispose(&_nodes);
}
@end

#else
#include "AMUIKitHost.h"
AMUIKitOps am_uikit_host_ops(void) {
  AMUIKitOps o;
  am_memset(&o, 0, sizeof(o));
  return o;
}
#endif
