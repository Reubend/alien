/* AMUIKitHostChrome.h -- SF Symbols, image cache, semantic chrome & frame helpers.
 * Internal implementation fragment included only by AMUIKitHost.m. */

static void applyFont(AMUIKitViewController *vc, AMUIKitNode *n) {
  UIFont *f = nil;
  if (vc.measureAttrCache) {
    uint64_t k = ((uint64_t)(uint16_t)n.fontWeight << 32) | (uint32_t)n.fontSize;
    NSDictionary<NSAttributedStringKey, id> *attrs = [vc.measureAttrCache objectForKey:@(k)];
    if (!attrs) {
      CGFloat size = [[UIFontMetrics defaultMetrics] scaledValueForValue:pt(n.fontSize)];
      f = [UIFont systemFontOfSize:size weight:weight(n.fontWeight)];
      if (f) [vc.measureAttrCache setObject:@{NSFontAttributeName : f} forKey:@(k)];
    } else {
      f = attrs[NSFontAttributeName];
    }
  }
  if (!f) {
    CGFloat size = [[UIFontMetrics defaultMetrics] scaledValueForValue:pt(n.fontSize)];
    f = [UIFont systemFontOfSize:size weight:weight(n.fontWeight)];
  }
  if (n.kind == AM_VIEW_TEXT) {
    UILabel *lbl = (UILabel *)n.view;
    if (lbl.font != f) lbl.font = f;
  } else if (n.kind == AM_VIEW_BUTTON) {
    UILabel *tl = ((UIButton *)n.view).titleLabel;
    if (tl.font != f) tl.font = f;
  } else if (n.kind == AM_VIEW_TEXT_FIELD) {
    UITextField *tf = (UITextField *)n.view;
    if (tf.font != f) tf.font = f;
  }
}

static NSString *sfSymbolForIcon(NSString *name) {
  static NSDictionary<NSString *, NSString *> *map = nil;
  if (!map) {
    map = @{
      @"heart": @"heart",
      @"heart.fill": @"heart.fill",
      @"comment": @"bubble.right",
      @"share": @"square.and.arrow.up",
      @"send": @"paperplane",
      @"bookmark": @"bookmark",
      @"bookmark.fill": @"bookmark.fill",
      @"more": @"ellipsis",
      @"home": @"house",
      @"home.fill": @"house.fill",
      @"feed": @"photo.stack.fill",
      @"worlds": @"globe.americas",
      @"worlds.fill": @"globe.americas.fill",
      @"albums": @"square.grid.2x2",
      @"albums.fill": @"square.grid.2x2.fill",
      @"studio": @"slider.horizontal.3",
      @"search": @"magnifyingglass",
      @"add": @"plus.circle",
      @"bell": @"bell",
      @"camera": @"camera",
      @"verified": @"checkmark.seal.fill",
      @"sparkles": @"sparkles",
      @"pin": @"mappin.and.ellipse",
      @"refresh": @"arrow.clockwise",
      @"sun": @"sun.max.fill",
      @"moon": @"moon.stars.fill",
      @"expand": @"arrow.up.left.and.arrow.down.right",
    };
  }
  return map[name] ?: name;
}

static NSCache<NSString *, UIImage *> *photoAssetCache(void) {
  static NSCache<NSString *, UIImage *> *cache = nil;
  static dispatch_once_t once;
  dispatch_once(&once, ^{
    cache = [NSCache new];
    cache.countLimit = 256;
    cache.totalCostLimit = 64 * 1024 * 1024;
  });
  return cache;
}

static NSOperationQueue *photoDecodeQueue(void) {
  static NSOperationQueue *q = nil;
  static dispatch_once_t once;
  dispatch_once(&once, ^{
    q = [NSOperationQueue new];
    q.name = @"com.alien.touch.photo_decode";
    q.qualityOfService = NSQualityOfServiceUserInitiated;
    q.maxConcurrentOperationCount = 4;
  });
  return q;
}

static dispatch_queue_t photoPrefetchQueue(void) {
  static dispatch_queue_t q = nil;
  static dispatch_once_t once;
  dispatch_once(&once, ^{
    dispatch_queue_attr_t attr = dispatch_queue_attr_make_with_qos_class(
        DISPATCH_QUEUE_SERIAL, QOS_CLASS_UTILITY, 0);
    q = dispatch_queue_create("com.alien.touch.photo_prefetch", attr);
  });
  return q;
}

/* Parse non-negative base-10 ASCII digits strictly; returns NO on empty or non-digit characters. */
static BOOL parseStrictDecimalDigits(NSString *s, NSInteger *outVal) {
  NSUInteger n = s.length;
  if (n == 0 || n > 9) return NO;
  NSInteger val = 0;
  for (NSUInteger i = 0; i < n; ++i) {
    unichar c = [s characterAtIndex:i];
    if (c < '0' || c > '9') return NO;
    val = val * 10 + (NSInteger)(c - '0');
  }
  *outVal = val;
  return YES;
}

/* Pre-decode upcoming bundled photo_NNN assets off the main thread on image transitions/cache misses
 * so 120 Hz LazyList scroll turns hit warm decoded bitmaps in photoAssetCache(). Coalesces repeated
 * calls for the same base index and remembers only missing bundle keys so evicted valid photos can
 * always be re-prefetched cleanly. */
static void prefetchBundledPhotoSiblings(NSString *assetId) {
  if (![assetId hasPrefix:@"photo_"]) return;
  NSString *numStr = [assetId substringFromIndex:6];
  NSInteger baseIdx = 0;
  if (!parseStrictDecimalDigits(numStr, &baseIdx)) return;
  static NSInteger lastPrefetchedBase = -1;
  if (baseIdx == lastPrefetchedBase) return;
  lastPrefetchedBase = baseIdx;
  BOOL zeroPadded = (numStr.length >= 2 && [numStr characterAtIndex:0] == '0');
  NSUInteger digits = numStr.length;
  NSCache<NSString *, UIImage *> *cache = photoAssetCache();
  static NSMutableSet<NSString *> *missingKeys = nil;
  dispatch_async(photoPrefetchQueue(), ^{
    if (!missingKeys) missingKeys = [NSMutableSet setWithCapacity:16];
    for (NSInteger off = 1; off <= 3; ++off) {
      NSInteger nxt = baseIdx + off;
      NSString *key = zeroPadded
          ? [NSString stringWithFormat:@"photo_%0*ld", (int)digits, (long)nxt]
          : [NSString stringWithFormat:@"photo_%ld", (long)nxt];
      if ([cache objectForKey:key] || [missingKeys containsObject:key]) continue;
      NSString *bp = [[NSBundle mainBundle] pathForResource:key ofType:@"jpg"];
      if (!bp) bp = [[NSBundle mainBundle] pathForResource:key ofType:@"png"];
      if (!bp) {
        if (missingKeys.count < 256) [missingKeys addObject:key];
        continue;
      }
      UIImage *raw = [UIImage imageWithContentsOfFile:bp];
      if (!raw) {
        if (missingKeys.count < 256) [missingKeys addObject:key];
        continue;
      }
      UIImage *ready = raw;
      if (@available(iOS 15.0, *)) {
        UIImage *prep = [raw imageByPreparingForDisplay];
        if (prep) ready = prep;
      }
      NSUInteger cost = (NSUInteger)(ready.size.width * ready.size.height * ready.scale * ready.scale * 4.0);
      [cache setObject:ready forKey:key cost:cost > 0 ? cost : 1];
    }
  });
}

static BOOL rgbaIsDark(int32_t x) {
  uint32_t u = (uint32_t)x;
  double r = (double)((u >> 24) & 0xFF) / 255.0;
  double g = (double)((u >> 16) & 0xFF) / 255.0;
  double b = (double)((u >> 8) & 0xFF) / 255.0;
  return (0.299 * r + 0.587 * g + 0.114 * b) < 0.28;
}

static BOOL chromeOwnsBackground(NSString *role) {
  return [role isEqualToString:@"chrome:nav"] ||
         [role isEqualToString:@"chrome:tabbar"] ||
         [role isEqualToString:@"chrome:glass_pill"] ||
         [role isEqualToString:@"chrome:tab_active"] ||
         [role isEqualToString:@"chrome:chip"] ||
         [role isEqualToString:@"chrome:chip_active"] ||
         [role isEqualToString:@"chrome:action_btn"] ||
         [role isEqualToString:@"chrome:fab"];
}

static BOOL chromeOwnsBorder(NSString *role) {
  return [role isEqualToString:@"chrome:glass_pill"] ||
         [role isEqualToString:@"chrome:chip"] ||
         [role isEqualToString:@"chrome:chip_active"] ||
         [role isEqualToString:@"chrome:card"];
}

static BOOL isTintedChromeRole(NSString *role) {
  return [role isEqualToString:@"chrome:tab_active"] ||
         [role isEqualToString:@"chrome:chip_active"];
}

static UIColor *activeTintedChromeColorForNode(AMUIKitNode *n) {
  for (AMUIKitNode *cur = n; cur != nil; cur = cur.parent) {
    if ([cur.chromeRole isEqualToString:@"chrome:tab_active"])
      return UIColor.systemBlueColor;
    if ([cur.chromeRole isEqualToString:@"chrome:chip_active"])
      return UIColor.whiteColor;
  }
  return nil;
}

static void tintIOSDescendants(AMUIKitViewController *vc, UIView *v, UIColor *c, BOOL setTextColor);
static void restoreIOSDescendantColors(AMUIKitViewController *vc, UIView *v);

static void applyTintedChromeColor(AMUIKitViewController *vc, AMUIKitNode *n, UIColor *c) {
  if (n.kind == AM_VIEW_BUTTON) {
    [(UIButton *)n.view setTitleColor:c forState:UIControlStateNormal];
    return;
  }
  if (n.kind == AM_VIEW_TEXT) {
    ((UILabel *)n.view).textColor = c;
    return;
  }
  if (n.kind == AM_VIEW_IMAGE) {
    if (n.isIcon) {
      n.view.tintColor = c;
    }
    return;
  }
  tintIOSDescendants(vc, n.view, c, YES);
}

static void syncChromeLayout(AMUIKitViewController *vc, AMUIKitNode *n) {
  if (!n.chromeTinted) {
    if ([n.chromeRole isEqualToString:@"chrome:tab_active"]) {
      applyTintedChromeColor(vc, n, UIColor.systemBlueColor);
      n.chromeTinted = YES;
    } else if ([n.chromeRole isEqualToString:@"chrome:chip_active"]) {
      applyTintedChromeColor(vc, n, UIColor.whiteColor);
      n.chromeTinted = YES;
    }
  }
  if (!n.blurView)
    return;
  CGRect f = n.view.bounds;
  UIEdgeInsets sa = vc.viewIfLoaded ? vc.view.safeAreaInsets : UIEdgeInsetsZero;
  if ([n.chromeRole isEqualToString:@"chrome:nav"]) {
    f.origin.y -= sa.top;
    f.size.height += sa.top;
  } else if ([n.chromeRole isEqualToString:@"chrome:tabbar"]) {
    /* iOS 26 Liquid Glass floating capsule bar when tall enough, else full safe bottom chrome. */
    if (f.size.width >= 200.0 && f.size.height >= 44.0) {
      f = CGRectInset(f, 12.0, 4.0);
      n.blurView.layer.cornerRadius = MIN(26.0, f.size.height * 0.5);
      if (@available(iOS 13.0, *))
        n.blurView.layer.cornerCurve = kCACornerCurveContinuous;
      n.blurView.clipsToBounds = YES;
      n.blurView.layer.borderWidth = 0.5;
      n.blurView.layer.borderColor =
          [[UIColor separatorColor] colorWithAlphaComponent:0.35].CGColor;
    } else {
      f.size.height += sa.bottom;
    }
  }
  n.blurView.frame = f;
  if ([n.chromeRole isEqualToString:@"chrome:glass_pill"]) {
    n.blurView.layer.cornerRadius = n.view.layer.cornerRadius;
    n.blurView.clipsToBounds = YES;
  }
}


static void tintIOSDescendants(AMUIKitViewController *vc, UIView *v, UIColor *c, BOOL setTextColor) {
  for (UIView *sub in v.subviews) {
    AMUIKitNode *cn = nodeForView(vc, sub);
    if (cn && isTintedChromeRole(cn.chromeRole)) {
      continue;
    }
    if ([sub isKindOfClass:[UIButton class]]) {
      if (setTextColor) {
        [(UIButton *)sub setTitleColor:c forState:UIControlStateNormal];
      }
      continue;
    }
    if ([sub isKindOfClass:[UIImageView class]] && (!cn || cn.isIcon)) {
      sub.tintColor = c;
    } else if (setTextColor && [sub isKindOfClass:[UILabel class]]) {
      ((UILabel *)sub).textColor = c;
    }
    tintIOSDescendants(vc, sub, c, setTextColor);
  }
}

static void restoreIOSDescendantColors(AMUIKitViewController *vc, UIView *v) {
  for (UIView *sub in v.subviews) {
    AMUIKitNode *cn = nodeForView(vc, sub);
    if (cn && isTintedChromeRole(cn.chromeRole)) {
      continue;
    }
    if (cn) {
      if (cn.kind == AM_VIEW_IMAGE) {
        ((UIImageView *)sub).tintColor = cn.isIcon ? (cn.hasFgColor ? cn.fgColor : UIColor.labelColor) : nil;
      } else if (cn.kind == AM_VIEW_TEXT) {
        ((UILabel *)sub).textColor = cn.hasFgColor ? cn.fgColor : UIColor.labelColor;
      } else if (cn.kind == AM_VIEW_BUTTON) {
        [(UIButton *)sub setTitleColor:(cn.hasFgColor ? cn.fgColor : UIColor.labelColor)
                              forState:UIControlStateNormal];
        continue;
      }
    }
    restoreIOSDescendantColors(vc, sub);
  }
}

static void updateChromeCardAppearance(AMUIKitNode *n, BOOL dark) {
  UIView *v = n.view;
  if (@available(iOS 13.0, *))
    v.layer.cornerCurve = kCACornerCurveContinuous;
  if (dark) {
    v.layer.borderWidth = 0.5;
    v.layer.borderColor = [[UIColor whiteColor] colorWithAlphaComponent:0.10].CGColor;
    v.layer.shadowOpacity = 0.0f;
  } else {
    v.layer.borderWidth = 0.0;
    v.layer.shadowColor = UIColor.blackColor.CGColor;
    v.layer.shadowOpacity = 0.06f;
    v.layer.shadowRadius = 10.0;
    v.layer.shadowOffset = CGSizeMake(0, 3);
  }
}

static void applyChromeRootTheme(AMUIKitViewController *vc, AMUIKitNode *n, BOOL dark) {
  UIUserInterfaceStyle st = dark ? UIUserInterfaceStyleDark : UIUserInterfaceStyleLight;
  BOOL styleChanged = (vc.overrideUserInterfaceStyle != st);
  UIColor *canvas = dark ? UIColor.blackColor : UIColor.systemGroupedBackgroundColor;
  [CATransaction begin];
  [CATransaction setDisableActions:YES];
  if (styleChanged) {
    vc.themeSwitching = YES;
    vc.overrideUserInterfaceStyle = st;
    __weak AMUIKitViewController *wvc = vc;
    dispatch_async(dispatch_get_main_queue(), ^{
      AMUIKitViewController *svc = wvc;
      if (svc) {
        svc.themeSwitching = NO;
        [svc setNeedsStatusBarAppearanceUpdate];
      }
    });
  }
  vc.view.backgroundColor = canvas;
  n.view.backgroundColor = canvas;
  if (styleChanged) {
    AMUIKitNode *other;
    for (uint32_t i = 0; (other = node_map_next(&vc->_nodes, &i));) {
      if (other != n && [other.chromeRole isEqualToString:@"chrome:card"]) {
        updateChromeCardAppearance(other, dark);
      }
    }
  }
  [CATransaction commit];
}

static void restoreTintedChromeSubtree(AMUIKitViewController *vc, AMUIKitNode *n) {
  UIView *v = n.view;
  if (n.kind == AM_VIEW_BUTTON) {
    [(UIButton *)v setTitleColor:(n.hasFgColor ? n.fgColor : UIColor.labelColor)
                        forState:UIControlStateNormal];
  } else if (n.kind == AM_VIEW_TEXT) {
    ((UILabel *)v).textColor = n.hasFgColor ? n.fgColor : UIColor.labelColor;
  } else if (n.kind == AM_VIEW_IMAGE) {
    ((UIImageView *)v).tintColor = n.isIcon ? (n.hasFgColor ? n.fgColor : UIColor.labelColor) : nil;
  } else {
    restoreIOSDescendantColors(vc, v);
  }
}

static void clearChromeRole(AMUIKitViewController *vc, AMUIKitNode *n) {
  NSString *oldRole = n.chromeRole;
  if (n.blurView) {
    [n.blurView removeFromSuperview];
    n.blurView = nil;
  }
  n.chromeRole = nil;
  n.chromeTinted = NO;
  if (!oldRole.length) return;
  UIView *v = n.view;
  v.backgroundColor = n.hasBgRgba ? color(n.lastBgRgba) : nil;
  v.layer.cornerRadius = n.hasRadiusQ4 ? pt(n.lastRadiusQ4) : 0.0;
  v.layer.borderWidth = n.hasBorderWQ4 ? pt(n.lastBorderWQ4) : 0.0;
  v.layer.borderColor = n.hasBorderRgba ? color(n.lastBorderRgba).CGColor : NULL;
  v.layer.shadowOpacity = 0.0f;
  v.layer.shadowRadius = 0.0;
  v.layer.shadowOffset = CGSizeZero;
  if (isTintedChromeRole(oldRole)) {
    UIColor *ancTint = activeTintedChromeColorForNode(n.parent);
    if (ancTint) {
      applyTintedChromeColor(vc, n, ancTint);
    } else {
      restoreTintedChromeSubtree(vc, n);
    }
  }
}

static void applyChromeRole(AMUIKitViewController *vc, AMUIKitNode *n, NSString *role) {
  BOOL sameRole = (n.chromeRole && [n.chromeRole isEqualToString:role]);
  if (!sameRole && n.chromeRole.length) {
    clearChromeRole(vc, n);
  }
  n.chromeRole = role;
  if (!sameRole) {
    n.chromeTinted = NO;
  }
  UIView *v = n.view;
  if ([role isEqualToString:@"chrome:root"]) {
    v.clipsToBounds = NO;
    if (n.hasBgRgba) {
      applyChromeRootTheme(vc, n, rgbaIsDark(n.lastBgRgba));
    }
  } else if ([role isEqualToString:@"chrome:nav"] || [role isEqualToString:@"chrome:tabbar"]) {
    v.clipsToBounds = NO;
    v.backgroundColor = UIColor.clearColor;
    if (!n.blurView) {
      UIBlurEffectStyle bs = [role isEqualToString:@"chrome:tabbar"]
                                 ? UIBlurEffectStyleSystemMaterial
                                 : UIBlurEffectStyleSystemChromeMaterial;
      UIBlurEffect *fx = [UIBlurEffect effectWithStyle:bs];
      UIVisualEffectView *bv = [[UIVisualEffectView alloc] initWithEffect:fx];
      bv.userInteractionEnabled = NO;
      [v insertSubview:bv atIndex:0];
      n.blurView = bv;
    }
    if ([role isEqualToString:@"chrome:tabbar"]) {
      v.layer.shadowColor = UIColor.blackColor.CGColor;
      v.layer.shadowOpacity = 0.14f;
      v.layer.shadowRadius = 14.0;
      v.layer.shadowOffset = CGSizeMake(0, 4);
    }
    syncChromeLayout(vc, n);
  } else if ([role isEqualToString:@"chrome:glass_pill"]) {
    v.backgroundColor = UIColor.clearColor;
    v.layer.borderWidth = 0.5;
    v.layer.borderColor = [[UIColor whiteColor] colorWithAlphaComponent:0.26].CGColor;
    if (!n.blurView) {
      UIBlurEffect *fx = [UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemUltraThinMaterialDark];
      UIVisualEffectView *bv = [[UIVisualEffectView alloc] initWithEffect:fx];
      bv.userInteractionEnabled = NO;
      [v insertSubview:bv atIndex:0];
      n.blurView = bv;
    }
    syncChromeLayout(vc, n);
  } else if ([role isEqualToString:@"chrome:tab_active"]) {
    /* iOS 26 Liquid Glass active tab pill: subtle translucent Cupertino systemBlue glow. */
    v.backgroundColor = [[UIColor systemBlueColor] colorWithAlphaComponent:0.15];
    applyTintedChromeColor(vc, n, UIColor.systemBlueColor);
    n.chromeTinted = NO;
    v.layer.cornerRadius = 18.0;
    if (@available(iOS 13.0, *))
      v.layer.cornerCurve = kCACornerCurveContinuous;
  } else if ([role isEqualToString:@"chrome:chip"]) {
    v.backgroundColor = UIColor.secondarySystemFillColor;
    v.layer.borderWidth = 0.5;
    v.layer.borderColor = [[UIColor separatorColor] colorWithAlphaComponent:0.22].CGColor;
    if (@available(iOS 13.0, *))
      v.layer.cornerCurve = kCACornerCurveContinuous;
  } else if ([role isEqualToString:@"chrome:chip_active"]) {
    v.backgroundColor = UIColor.systemBlueColor;
    v.layer.borderWidth = 0.0;
    applyTintedChromeColor(vc, n, UIColor.whiteColor);
    n.chromeTinted = NO;
    if (@available(iOS 13.0, *))
      v.layer.cornerCurve = kCACornerCurveContinuous;
  } else if ([role isEqualToString:@"chrome:action_btn"]) {
    v.backgroundColor = UIColor.secondarySystemFillColor;
    if (@available(iOS 13.0, *))
      v.layer.cornerCurve = kCACornerCurveContinuous;
  } else if ([role isEqualToString:@"chrome:fab"]) {
    v.backgroundColor = UIColor.systemBlueColor;
    v.layer.shadowColor = UIColor.systemBlueColor.CGColor;
    v.layer.shadowOpacity = 0.30f;
    v.layer.shadowRadius = 10.0;
    v.layer.shadowOffset = CGSizeMake(0, 4);
    if (@available(iOS 13.0, *))
      v.layer.cornerCurve = kCACornerCurveContinuous;
  } else if ([role isEqualToString:@"chrome:card"]) {
    updateChromeCardAppearance(n, vc.overrideUserInterfaceStyle == UIUserInterfaceStyleDark);
  } else if ([role isEqualToString:@"chrome:heart_burst"]) {
    v.layer.shadowColor = UIColor.blackColor.CGColor;
    v.layer.shadowOpacity = 0.42f;
    v.layer.shadowRadius = 10.0;
    v.layer.shadowOffset = CGSizeMake(0, 4);
    if (n.kind == AM_VIEW_IMAGE) {
      UIImageSymbolConfiguration *cfg =
          [UIImageSymbolConfiguration configurationWithPointSize:68.0 weight:UIImageSymbolWeightSemibold];
      UIImage *sym = [UIImage systemImageNamed:@"heart.fill" withConfiguration:cfg];
      ((UIImageView *)v).image = [sym imageWithRenderingMode:UIImageRenderingModeAlwaysTemplate];
    }
  }
}

/* Normative bounds + center frame application (NEVER view.frame, ALIEN-UI-DESIGN §2.2.B). */
static void applyFrame(AMUIKitViewController *vc, AMUIKitNode *n) {
  CGRect frame = n.layoutFrame;
  UIScrollView *body = n.presentationContent;
  BOOL presented = body && n.view.superview == body;
  if (presented)
    frame.origin.y -= pt(q4(vc.view.safeAreaInsets.top));
  CGRect targetBounds = CGRectMake(0, 0, frame.size.width, frame.size.height);
  CGPoint targetCenter = CGPointMake(frame.origin.x + frame.size.width * 0.5,
                                     frame.origin.y + frame.size.height * 0.5);
  if (!CGRectEqualToRect(n.view.bounds, targetBounds))
    n.view.bounds = targetBounds;
  if (!CGPointEqualToPoint(n.view.center, targetCenter))
    n.view.center = targetCenter;
  syncChromeLayout(vc, n);
  if (n.kind == AM_VIEW_NATIVE && n.nativeHostedView) {
    n.nativeHostedView.frame = n.view.bounds;
  }
  n.hasAppliedInitialFrame = YES;
  if (presented) {
    CGSize extent = CGSizeMake(MAX(0, CGRectGetMaxX(frame)),
                               MAX(0, CGRectGetMaxY(frame)));
    if (!CGSizeEqualToSize(body.contentSize, extent))
      body.contentSize = extent;
  }
}
