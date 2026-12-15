/* AMUIKitHostPresent.h -- Presentation stack, LazyList windowing, scroll & text measurement ops.
 * Internal implementation fragment included only by AMUIKitHost.m. */

static AMUIKitDismissControl *dismissControl(AMUIKitViewController *vc,
                                             const AmIosPresentation *entry,
                                             uint32_t depth,
                                             NSString *title) {
  AMUIKitDismissControl *button =
      [[AMUIKitDismissControl alloc] initWithFrame:CGRectZero];
  [button setTitleColor:vc.view.tintColor forState:UIControlStateNormal];
  button.screenId = entry->screen_id;
  button.resultingDepth = depth;
  [button setTitle:title forState:UIControlStateNormal];
  [button addTarget:vc
                action:@selector(dismissPresentation:)
      forControlEvents:UIControlEventTouchUpInside];
  return button;
}

/* Keep chrome outside the clipped body. The outer scroll view exposes
 * overflow without changing the engine's viewport for any nested list. */
static void attachPresentedBody(AMUIKitViewController *vc, AMUIKitNode *n,
                                UIView *card, CGFloat top, CGFloat bottom) {
  CGRect bounds = card.bounds;
  UIScrollView *body = [[UIScrollView alloc] initWithFrame:CGRectMake(
      0, top, bounds.size.width, MAX(0, bounds.size.height - top - bottom))];
  body.contentInsetAdjustmentBehavior = UIScrollViewContentInsetAdjustmentNever;
  body.scrollsToTop = NO;
  body.autoresizingMask = UIViewAutoresizingFlexibleWidth |
                          UIViewAutoresizingFlexibleHeight;
  body.clipsToBounds = YES;
  [card addSubview:body];
  n.presentationContent = body;
  [body addSubview:n.view];
  applyFrame(vc, n);
}

static BOOL nodeHasChromeNav(AMUIKitNode *n) {
  if (!n) return NO;
  if ([n.chromeRole isEqualToString:@"chrome:nav"]) return YES;
  for (AMUIKitNode *c in n.children) {
    if ([c.chromeRole isEqualToString:@"chrome:nav"]) return YES;
  }
  return NO;
}

static uint8_t effectiveNavTx(AMUIKitNode *n) {
  return n.hasNavTransition ? n.navTransition : 2U;
}

static void animateNavPush(UIView *entering, UIView *underlay, uint8_t tx, CGFloat width) {
  if (tx == 0 || UIAccessibilityIsReduceMotionEnabled()) return;
  if (tx == 1) {
    entering.alpha = 0.0;
    [UIView animateWithDuration:0.22 delay:0 options:UIViewAnimationOptionCurveEaseOut
                     animations:^{ entering.alpha = 1.0; } completion:nil];
    return;
  }
  entering.transform = CGAffineTransformMakeTranslation(width, 0);
  entering.layer.shadowColor = UIColor.blackColor.CGColor;
  entering.layer.shadowOpacity = 0.32f;
  entering.layer.shadowRadius = 16.0;
  entering.layer.shadowOffset = CGSizeMake(-6.0, 0);
  UISpringTimingParameters *tp = [[UISpringTimingParameters alloc] initWithDampingRatio:0.92 initialVelocity:CGVectorMake(0, 0)];
  UIViewPropertyAnimator *anim = [[UIViewPropertyAnimator alloc] initWithDuration:0.34 timingParameters:tp];
  [anim addAnimations:^{
    entering.transform = CGAffineTransformIdentity;
    if (underlay) underlay.transform = CGAffineTransformMakeTranslation(-width * 0.24, 0);
  }];
  [anim addCompletion:^(UIViewAnimatingPosition pos) {
    (void)pos;
    entering.layer.shadowOpacity = 0.0f;
  }];
  [anim startAnimation];
}

static void animateNavPop(UIView *hostView, UIView *departing, UIView *underlay, uint8_t tx, CGFloat width) {
  if (!hostView || !departing || tx == 0 || UIAccessibilityIsReduceMotionEnabled()) {
    if (underlay) underlay.transform = CGAffineTransformIdentity;
    return;
  }
  UIView *snap = [departing snapshotViewAfterScreenUpdates:NO];
  if (!snap) {
    if (underlay) underlay.transform = CGAffineTransformIdentity;
    return;
  }
  snap.frame = departing.frame;
  snap.userInteractionEnabled = NO;
  snap.accessibilityElementsHidden = YES;
  [hostView addSubview:snap];
  if (underlay && tx == 2) underlay.transform = CGAffineTransformMakeTranslation(-width * 0.24, 0);
  UISpringTimingParameters *tp = [[UISpringTimingParameters alloc] initWithDampingRatio:0.94 initialVelocity:CGVectorMake(0, 0)];
  UIViewPropertyAnimator *anim = [[UIViewPropertyAnimator alloc] initWithDuration:0.30 timingParameters:tp];
  [anim addAnimations:^{
    if (tx == 1) snap.alpha = 0.0;
    else snap.transform = CGAffineTransformMakeTranslation(width, 0);
    if (underlay) underlay.transform = CGAffineTransformIdentity;
  }];
  [anim addCompletion:^(UIViewAnimatingPosition pos) {
    (void)pos;
    [snap removeFromSuperview];
  }];
  [anim startAnimation];
}

static int ui_present(void *c, const AmIosPresentation *es, uint8_t depth,
                      uint32_t ep) {
  AMUIKitViewController *vc = VC(c);
  NSUInteger oldNavCount = vc.modalViews.count;
  id lastModal = oldNavCount > 0 ? vc.modalViews.lastObject : nil;
  UIView *prevTop = [lastModal isKindOfClass:UIView.class] ? (UIView *)lastModal : nil;
  uint8_t prevTopTx = prevTop ? (uint8_t)prevTop.tag : 0;
  NSArray<NSNumber *> *oldIds = [vc.modalScreenIds copy];
  BOOL samePrefix = (depth >= oldNavCount && oldNavCount > 0);
  if (samePrefix) {
    for (NSUInteger i = 0; i < oldNavCount; i++) {
      if (oldIds[i].unsignedIntValue != es[i].screen_id || es[i].pres_kind != AM_PRES_NAV) {
        samePrefix = NO;
        break;
      }
    }
  }
  /* Fast path: identical AM_PRES_NAV stack prefix preserves existing overlays in place
   * so likes/comments/scroll never flash, and animates only newly pushed nav screens. */
  if (samePrefix && vc.presentedSheets.count == 0) {
    BOOL allNav = YES;
    for (uint32_t i = 0; i < depth; i++) {
      if (es[i].pres_kind != AM_PRES_NAV) { allNav = NO; break; }
    }
    if (allNav) {
      for (uint32_t i = 0; i < (uint32_t)oldNavCount; i++) {
        AMUIKitNode *rn = N(vc, es[i].root_node_id);
        id mv = vc.modalViews[i];
        if (rn && [mv isKindOfClass:UIView.class]) {
          ((UIView *)mv).tag = effectiveNavTx(rn);
        }
      }
      for (uint32_t i = (uint32_t)oldNavCount; i < depth; i++) {
        AMUIKitNode *n = N(vc, es[i].root_node_id);
        if (!n) return AM_ERR_INVALID;
        id pushUnderObj = vc.modalViews.count > 0 ? vc.modalViews.lastObject : nil;
        UIView *underlay = [pushUnderObj isKindOfClass:UIView.class] ? (UIView *)pushUnderObj : vc.rootNodeView;
        UIView *overlay = [[UIView alloc] initWithFrame:vc.view.bounds];
        overlay.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
        overlay.accessibilityViewIsModal = (i + 1U == depth);
        overlay.backgroundColor = UIColor.systemBackgroundColor;
        uint8_t tx = effectiveNavTx(n);
        overlay.tag = tx;
        [overlay addSubview:n.view];
        applyFrame(vc, n);
        if (!nodeHasChromeNav(n)) {
          NSString *title = S(es[i].title_utf8, es[i].title_len);
          AMUIKitDismissControl *dismiss = dismissControl(vc, &es[i], i, @"Back");
          dismiss.viewEpoch = ep;
          UIView *bar = [[UIView alloc] initWithFrame:CGRectMake(0, 0, overlay.bounds.size.width, 56)];
          bar.autoresizingMask = UIViewAutoresizingFlexibleWidth;
          bar.backgroundColor = UIColor.secondarySystemBackgroundColor;
          UILabel *label = [[UILabel alloc] initWithFrame:CGRectMake(72, 0, MAX(0, bar.bounds.size.width - 144), 56)];
          label.autoresizingMask = UIViewAutoresizingFlexibleWidth;
          label.textAlignment = NSTextAlignmentCenter;
          label.text = title;
          dismiss.frame = CGRectMake(8, 8, 64, 40);
          [bar addSubview:label];
          [bar addSubview:dismiss];
          [overlay addSubview:bar];
        }
        [vc.view addSubview:overlay];
        [vc.modalViews addObject:overlay];
        [vc.modalScreenIds addObject:@(es[i].screen_id)];
        if (!vc.suppressAnimations &&
            !am_ios_host_is_bulk_update(vc.alienHost) &&
            !am_ios_host_is_full_reset(vc.alienHost)) {
          [overlay layoutIfNeeded];
          animateNavPush(overlay, underlay, tx, vc.view.bounds.size.width);
        }
      }
      for (NSUInteger i = 0; i < vc.modalViews.count; i++) {
        id mv = vc.modalViews[i];
        if ([mv isKindOfClass:UIView.class]) {
          ((UIView *)mv).accessibilityViewIsModal = (i + 1U == vc.modalViews.count);
        }
      }
      return AM_OK;
    }
  }
  /* Pop path: strict prefix pop of AM_PRES_NAV stack -> snapshot & slide departing screen out! */
  BOOL isNavPop = (oldNavCount > depth && vc.presentedSheets.count == 0);
  if (isNavPop) {
    for (uint32_t i = 0; i < depth; i++) {
      if (oldIds[i].unsignedIntValue != es[i].screen_id || es[i].pres_kind != AM_PRES_NAV) {
        isNavPop = NO;
        break;
      }
    }
  }
  if (isNavPop && prevTop) {
    id popUnderObj = depth > 0 ? vc.modalViews[depth - 1] : nil;
    UIView *underlay = [popUnderObj isKindOfClass:UIView.class] ? (UIView *)popUnderObj : vc.rootNodeView;
    if (!vc.suppressAnimations &&
        !am_ios_host_is_bulk_update(vc.alienHost) &&
        !am_ios_host_is_full_reset(vc.alienHost)) {
      animateNavPop(vc.view, prevTop, underlay, prevTopTx, vc.view.bounds.size.width);
    } else if (underlay) {
      underlay.transform = CGAffineTransformIdentity;
    }
    while (vc.modalViews.count > depth) {
      id topObj = vc.modalViews.lastObject;
      if ([topObj isKindOfClass:UIView.class]) [(UIView *)topObj removeFromSuperview];
      [vc.modalViews removeLastObject];
      [vc.modalScreenIds removeLastObject];
    }
    if (vc.modalViews.count > 0 && [vc.modalViews.lastObject isKindOfClass:UIView.class]) {
      ((UIView *)vc.modalViews.lastObject).accessibilityViewIsModal = YES;
    }
    return AM_OK;
  }

  for (AMUIKitSheetController *sc in vc.presentedSheets) {
    if (sc.presentingViewController) [sc dismissViewControllerAnimated:NO completion:nil];
  }
  [vc.presentedSheets removeAllObjects];
  uint32_t prevDepth = (uint32_t)vc.modalViews.count;
  for (id v in vc.modalViews) {
    if ([v isKindOfClass:UIView.class]) [(UIView *)v removeFromSuperview];
  }
  [vc.modalViews removeAllObjects];
  [vc.modalScreenIds removeAllObjects];
  if (vc.rootNodeView) vc.rootNodeView.transform = CGAffineTransformIdentity;
  for (uint32_t i = 0; i < depth; i++) {
    AMUIKitNode *n = N(vc, es[i].root_node_id);
    if (!n)
      return AM_ERR_INVALID;
    UIView *overlay = [[UIView alloc] initWithFrame:vc.view.bounds];
    overlay.autoresizingMask = UIViewAutoresizingFlexibleWidth |
                               UIViewAutoresizingFlexibleHeight;
    overlay.accessibilityViewIsModal = i + 1U == depth;
    NSString *title = S(es[i].title_utf8, es[i].title_len);
    AMUIKitDismissControl *dismiss =
        dismissControl(vc, &es[i], i, @"Dismiss");
    dismiss.viewEpoch = ep;
    BOOL isNewTop = (i + 1U == depth) && (depth > prevDepth);
    BOOL hostAllowsAnim = !vc.suppressAnimations &&
                          !am_ios_host_is_bulk_update(vc.alienHost) &&
                          !am_ios_host_is_full_reset(vc.alienHost);
    BOOL canAnimate = hostAllowsAnim && !UIAccessibilityIsReduceMotionEnabled();

    if (es[i].pres_kind == AM_PRES_NAV) {
      overlay.backgroundColor = UIColor.systemBackgroundColor;
      uint8_t tx = effectiveNavTx(n);
      overlay.tag = tx;
      [overlay addSubview:n.view];
      applyFrame(vc, n);
      if (!nodeHasChromeNav(n)) {
        UIView *bar = [[UIView alloc]
            initWithFrame:CGRectMake(0, 0, overlay.bounds.size.width, 56)];
        bar.autoresizingMask = UIViewAutoresizingFlexibleWidth;
        bar.backgroundColor = UIColor.secondarySystemBackgroundColor;
        UILabel *label = [[UILabel alloc]
            initWithFrame:CGRectMake(72, 0, MAX(0, bar.bounds.size.width - 144),
                                     56)];
        label.autoresizingMask = UIViewAutoresizingFlexibleWidth;
        label.textAlignment = NSTextAlignmentCenter;
        label.text = title;
        dismiss.frame = CGRectMake(8, 8, 64, 40);
        [dismiss setTitle:@"Back" forState:UIControlStateNormal];
        [bar addSubview:label];
        [bar addSubview:dismiss];
        [overlay addSubview:bar];
      }
      id prevObj = (i > 0 && vc.modalViews.count > 0) ? vc.modalViews.lastObject : nil;
      UIView *underlay = [prevObj isKindOfClass:UIView.class] ? (UIView *)prevObj : vc.rootNodeView;
      [vc.view addSubview:overlay];
      [vc.modalViews addObject:overlay];
      [vc.modalScreenIds addObject:@(es[i].screen_id)];
      if (isNewTop && hostAllowsAnim) {
        [overlay layoutIfNeeded];
        animateNavPush(overlay, underlay, tx, vc.view.bounds.size.width);
      }
      continue;
    } else if (es[i].pres_kind == AM_PRES_SHEET) {
      /* On iOS 16+ with an attached window under AM_PROFILE_UI_V1, present a
       * native UISheetPresentationController (custom detent + dismiss guard).
       * Pre-iOS-16 or pre-window-attachment frames fall through to the overlay
       * sheet container below so presentation state stays deterministic. */
      if (vc.uiProfile == AM_PROFILE_UI_V1 && vc.viewIfLoaded.window != nil) {
        if (@available(iOS 16.0, *)) {
          AMUIKitSheetController *sc = [[AMUIKitSheetController alloc] init];
          sc.hostVC = vc;
          sc.screenId = es[i].screen_id;
          sc.viewEpoch = ep;
          sc.resultingDepth = i;
          sc.modalPresentationStyle = UIModalPresentationPageSheet;
          sc.modalInPresentation = YES;
          sc.view.backgroundColor = UIColor.systemBackgroundColor;
          UIScrollView *body = [[UIScrollView alloc] initWithFrame:sc.view.bounds];
          body.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
          body.contentInsetAdjustmentBehavior = UIScrollViewContentInsetAdjustmentNever;
          [sc.view addSubview:body];
          sc.bodyScroll = body;
          n.presentationContent = body;
          [body addSubview:n.view];
          applyFrame(vc, n);
          UISheetPresentationController *sp = sc.sheetPresentationController;
          if (sp) {
            sp.delegate = sc;
            CGFloat largeH = MAX(120.0, n.layoutFrame.size.height);
            UISheetPresentationControllerDetent *largeDetent =
                [UISheetPresentationControllerDetent
                    customDetentWithIdentifier:@"alien.sheet.large"
                                      resolver:^CGFloat(id<UISheetPresentationControllerDetentResolutionContext> ctx) {
                                        return MIN(largeH, ctx.maximumDetentValue);
                                      }];
            UISheetPresentationControllerDetent *medDetent =
                [UISheetPresentationControllerDetent mediumDetent];
            if (n.sheetDetent == AM_SHEET_DETENT_MEDIUM) {
              sp.detents = @[medDetent];
            } else if (n.sheetDetent == AM_SHEET_DETENT_MEDIUM_AND_LARGE) {
              sp.detents = @[medDetent, largeDetent];
              sp.selectedDetentIdentifier = UISheetPresentationControllerDetentIdentifierMedium;
            } else {
              sp.detents = @[largeDetent];
            }
            sp.prefersGrabberVisible = YES;
          }
          UIViewController *presenter = vc;
          while (presenter.presentedViewController) presenter = presenter.presentedViewController;
          [presenter presentViewController:sc animated:YES completion:nil];
          [vc.presentedSheets addObject:sc];
          [vc.modalViews addObject:(UIView *)[NSNull null]];
          [vc.modalScreenIds addObject:@(es[i].screen_id)];
          continue;
        }
      }
      overlay.backgroundColor = [UIColor colorWithWhite:0 alpha:0.35];
      AMUIKitDismissControl *backdrop =
          dismissControl(vc, &es[i], i, @"");
      backdrop.viewEpoch = ep;
      backdrop.frame = overlay.bounds;
      backdrop.autoresizingMask = UIViewAutoresizingFlexibleWidth |
                                  UIViewAutoresizingFlexibleHeight;
      [overlay addSubview:backdrop];
      UIView *card = [[UIView alloc]
          initWithFrame:CGRectInset(overlay.bounds, 20, 48)];
      card.autoresizingMask = UIViewAutoresizingFlexibleWidth |
                              UIViewAutoresizingFlexibleHeight;
      card.backgroundColor = UIColor.systemBackgroundColor;
      card.layer.cornerRadius = 16;
      UILabel *label = [[UILabel alloc]
          initWithFrame:CGRectMake(20, 8, MAX(0, card.bounds.size.width - 100),
                                   44)];
      label.autoresizingMask = UIViewAutoresizingFlexibleWidth;
      label.text = title;
      dismiss.frame = CGRectMake(MAX(0, card.bounds.size.width - 80), 8, 72, 44);
      dismiss.autoresizingMask = UIViewAutoresizingFlexibleLeftMargin;
      attachPresentedBody(vc, n, card, 56, 0);
      [card addSubview:label];
      [card addSubview:dismiss];
      [overlay addSubview:card];
      [vc.view addSubview:overlay];
      [vc.modalViews addObject:overlay];
      [vc.modalScreenIds addObject:@(es[i].screen_id)];
      if (isNewTop && canAnimate) {
        [overlay layoutIfNeeded];
        overlay.alpha = 0.0;
        card.transform = CGAffineTransformMakeTranslation(0, overlay.bounds.size.height);
        UISpringTimingParameters *tp = [[UISpringTimingParameters alloc] initWithDampingRatio:0.90 initialVelocity:CGVectorMake(0, 0)];
        UIViewPropertyAnimator *anim = [[UIViewPropertyAnimator alloc] initWithDuration:0.34 timingParameters:tp];
        [anim addAnimations:^{
          overlay.alpha = 1.0;
          card.transform = CGAffineTransformIdentity;
        }];
        [anim startAnimation];
      }
      continue;
    } else if (es[i].pres_kind == AM_PRES_ALERT) {
      overlay.backgroundColor = [UIColor colorWithWhite:0 alpha:0.45];
      AMUIKitDismissControl *backdrop =
          dismissControl(vc, &es[i], i, @"");
      backdrop.viewEpoch = ep;
      backdrop.frame = overlay.bounds;
      backdrop.autoresizingMask = UIViewAutoresizingFlexibleWidth |
                                  UIViewAutoresizingFlexibleHeight;
      [overlay addSubview:backdrop];
      CGFloat width = MIN(320, MAX(200, overlay.bounds.size.width - 48));
      UIView *card = [[UIView alloc]
          initWithFrame:CGRectMake((overlay.bounds.size.width - width) / 2,
                                   (overlay.bounds.size.height - 240) / 2,
                                   width, 240)];
      card.autoresizingMask = UIViewAutoresizingFlexibleTopMargin |
                              UIViewAutoresizingFlexibleBottomMargin |
                              UIViewAutoresizingFlexibleLeftMargin |
                              UIViewAutoresizingFlexibleRightMargin;
      card.backgroundColor = UIColor.systemBackgroundColor;
      card.layer.cornerRadius = 14;
      UILabel *label = [[UILabel alloc]
          initWithFrame:CGRectMake(20, 12, width - 40, 44)];
      label.textAlignment = NSTextAlignmentCenter;
      label.text = title;
      dismiss.frame = CGRectMake(20, 188, width - 40, 40);
      attachPresentedBody(vc, n, card, 56, 52);
      [card addSubview:label];
      [card addSubview:dismiss];
      [overlay addSubview:card];
      [vc.view addSubview:overlay];
      [vc.modalViews addObject:overlay];
      [vc.modalScreenIds addObject:@(es[i].screen_id)];
      if (isNewTop && canAnimate) {
        [overlay layoutIfNeeded];
        overlay.alpha = 0.0;
        card.transform = CGAffineTransformMakeScale(1.08, 1.08);
        UISpringTimingParameters *tp = [[UISpringTimingParameters alloc] initWithDampingRatio:0.86 initialVelocity:CGVectorMake(0, 0)];
        UIViewPropertyAnimator *anim = [[UIViewPropertyAnimator alloc] initWithDuration:0.24 timingParameters:tp];
        [anim addAnimations:^{
          overlay.alpha = 1.0;
          card.transform = CGAffineTransformIdentity;
        }];
        [anim startAnimation];
      }
      continue;
    } else {
      return AM_ERR_INVALID;
    }
  }
  return AM_OK;
}
/* Only discontinuities may stop native motion. Cancel while delegate
 * callbacks are suppressed, then change the physical projection. */
static void stopNativeScroll(UIScrollView *s) {
#if __IPHONE_OS_VERSION_MAX_ALLOWED >= 170400
  if (@available(iOS 17.4, *)) {
    [s stopScrollingAndZooming];
    return;
  }
#endif
  if (s.scrollEnabled) {
    s.scrollEnabled = NO;
    s.scrollEnabled = YES;
  }
}

static CGPoint physicalOffset(AMUIKitNode *n, UIScrollView *s, int64_t y) {
  CGFloat maxY = MAX(0, s.contentSize.height - s.bounds.size.height);
  CGFloat offset = n.scrollParked ? 0 : (CGFloat)(y - n.logicalBase) / 16.0;
  return CGPointMake(0, MIN(maxY, MAX(0, offset)));
}

static BOOL windowCoversNativeOffset(UIScrollView *s, const AmIosListWindow *w,
                                     int64_t surface, int32_t viewport) {
  int64_t y = am_clamp_i64(w->logical_base_y_q4 + q4(s.contentOffset.y),
      0, MAX(INT64_C(0), w->content_h_q4 - viewport));
  int64_t span = (int64_t)(w->end_idx - w->first_idx) * w->item_h_q4;
  return am_lazy_is_viewport_covered(y, w->content_h_q4, viewport,
      w->logical_base_y_q4, surface, w->window_origin_y_q4, span);
}

static int ui_window(void *c, uint32_t id, const AmIosListWindow *w) {
  AMUIKitViewController *vc = VC(c);
  AMUIKitNode *n = N(vc, id);
  if (!n || n.kind != AM_VIEW_LAZY_LIST)
    return AM_ERR_INVALID;
  UIScrollView *s = (UIScrollView *)n.view;
  int32_t viewport = q4(s.bounds.size.height);
  BOOL parked = viewport <= 0;
  /* Use the same scale as validation, even for detached presentation roots. */
  int64_t surface = am_lazy_phys_surface_q4(vc.displayScaleQ4);
  CGSize size = CGSizeMake(s.bounds.size.width,
      pt((int32_t)MIN(surface, w->content_h_q4)));
  BOOL reanchor = n.scrollParked != parked ||
      n.logicalBase != w->logical_base_y_q4 || n.windowJumpSeq != w->jump_seq ||
      !CGSizeEqualToSize(s.contentSize, size) ||
      (parked ? !CGPointEqualToPoint(s.contentOffset, CGPointZero)
              : !windowCoversNativeOffset(s, w, surface, viewport));
  n.scrollParked = parked;
  n.logicalBase = w->logical_base_y_q4;
  n.contentHeight = w->content_h_q4;
  n.listId = w->list_id;
  n.bindIncarnation = w->bind_incarnation;
  n.scrollGen = w->scroll_gen;
  n.jumpSeq = w->jump_seq;
  n.windowJumpSeq = w->jump_seq;
  n.committedScrollY = w->restore_scroll_y_q4;
  if (reanchor) {
    BOOL wasSuppressed = vc.suppressCallbacks;
    vc.suppressCallbacks = YES;
    stopNativeScroll(s);
    if (!CGSizeEqualToSize(s.contentSize, size))
      s.contentSize = size;
    [s setContentOffset:physicalOffset(n, s, n.committedScrollY) animated:NO];
    vc.suppressCallbacks = wasSuppressed;
  }
  if (parked)
    return AM_OK;
  __weak AMUIKitViewController *weakVC = vc;
  __weak AMUIKitNode *weakNode = n;
  dispatch_async(dispatch_get_main_queue(), ^{
    [weakVC retryPendingScrollForNode:weakNode];
  });
  return AM_OK;
}
static int ui_scroll(void *c, uint32_t id, int64_t y, uint32_t seq,
                     uint64_t incarnation, bool restore) {
  (void)restore;
  AMUIKitViewController *vc = VC(c);
  AMUIKitNode *n = N(vc, id);
  if (!n || ![n.view isKindOfClass:UIScrollView.class])
    return AM_ERR_INVALID;
  UIScrollView *s = (UIScrollView *)n.view;
  BOOL wasSuppressed = vc.suppressCallbacks;
  vc.suppressCallbacks = YES;
  n.committedScrollY = y;
  n.jumpSeq = seq;
  n.bindIncarnation = incarnation;
  if (n.kind == AM_VIEW_LAZY_LIST && q4(s.bounds.size.height) <= 0)
    n.scrollParked = YES;
  stopNativeScroll(s);
  [s setContentOffset:physicalOffset(n, s, y) animated:NO];
  vc.suppressCallbacks = wasSuppressed;
  return AM_OK;
}
/* Pack (fid,fw,fs) into a single 64-bit key. fid and fw are 16-bit; fs is
 * 32-bit, so the tuple fits with zero collisions. */
static NSNumber *measureAttrKey(uint16_t fid, uint16_t fw, int32_t fs) {
  uint64_t k = ((uint64_t)fid << 48) | ((uint64_t)fw << 32) | (uint32_t)fs;
  return @(k);
}

/* Build or reuse the cached (font, attributes-dict) bag for one
 * (fid,fw,fs) tuple. Called exclusively from ui_measure which runs on the
 * owner (main) thread; NSCache is internally synchronized, but we never
 * race the lookup+insert against a concurrent flush because flushing is
 * also main-thread-only. */
static NSDictionary<NSAttributedStringKey, id> *
measureAttrsFor(AMUIKitViewController *vc, uint16_t fid, uint16_t fw,
                int32_t fs) {
  NSCache<NSNumber *, NSDictionary<NSAttributedStringKey, id> *> *cache =
      vc.measureAttrCache;
  NSNumber *key = measureAttrKey(fid, fw, fs);
  NSDictionary<NSAttributedStringKey, id> *attrs = [cache objectForKey:key];
  if (attrs)
    return attrs;
  CGFloat scaled =
      [[UIFontMetrics defaultMetrics] scaledValueForValue:pt(fs)];
  UIFont *font = [UIFont systemFontOfSize:scaled weight:weight(fw)];
  attrs = @{NSFontAttributeName : font};
  [cache setObject:attrs forKey:key];
  return attrs;
}

/* Wave 26D: Apply AM_PROP_INPUT_TYPE / AM_PROP_RETURN_KEY / AM_PROP_FOCUSED to UITextField. */
static void applyTextFieldFormProp(AMUIKitNode *n, uint16_t p, int32_t x) {
  if (n.kind != AM_VIEW_TEXT_FIELD || ![n.view isKindOfClass:[UITextField class]]) return;
  UITextField *tf = (UITextField *)n.view;
  if (p == AM_PROP_INPUT_TYPE) {
    tf.secureTextEntry = (x == AM_INPUT_PASSWORD);
    tf.keyboardType = (x == AM_INPUT_EMAIL)    ? UIKeyboardTypeEmailAddress
                    : (x == AM_INPUT_NUMBER)   ? UIKeyboardTypeNumberPad
                    : (x == AM_INPUT_SEARCH)   ? UIKeyboardTypeWebSearch
                                               : UIKeyboardTypeDefault;
    BOOL noAuto = (x == AM_INPUT_EMAIL || x == AM_INPUT_PASSWORD);
    tf.autocapitalizationType = noAuto ? UITextAutocapitalizationTypeNone : UITextAutocapitalizationTypeSentences;
    tf.autocorrectionType = noAuto ? UITextAutocorrectionTypeNo : UITextAutocorrectionTypeDefault;
  } else if (p == AM_PROP_RETURN_KEY) {
    tf.returnKeyType = (x == AM_RETURN_DONE)   ? UIReturnKeyDone
                     : (x == AM_RETURN_NEXT)   ? UIReturnKeyNext
                     : (x == AM_RETURN_SEARCH) ? UIReturnKeySearch
                     : (x == AM_RETURN_SEND)   ? UIReturnKeySend
                                               : UIReturnKeyDefault;
  } else if (p == AM_PROP_FOCUSED) {
    n.desiredFocused = (x != 0);
    if (x != 0) {
      if (tf.window) {
        if (!tf.isFirstResponder) [tf becomeFirstResponder];
      } else {
        __weak AMUIKitNode *wn = n;
        __weak UITextField *wtf = tf;
        dispatch_async(dispatch_get_main_queue(), ^{
          AMUIKitNode *sn = wn;
          UITextField *stf = wtf;
          if (sn && sn.desiredFocused && stf && stf.window && !stf.isFirstResponder)
            [stf becomeFirstResponder];
        });
      }
    } else if (tf.isFirstResponder) {
      [tf resignFirstResponder];
    }
  }
}

static int ui_measure(void *c, uint16_t fid, uint16_t fw, int32_t fs,
                      int32_t mw, uint16_t ml, const uint8_t *s, uint16_t z,
                      int32_t *ow, int32_t *oh) {
  AMUIKitViewController *vc = VC(c);
  NSString *x = S(s, z);
  NSString *skey = nil;
  if (z <= 160U) {
    skey = [NSString stringWithFormat:@"%u:%u:%d:%d:%u:%@", fid, fw, fs, mw, ml, x];
    NSNumber *cached = [vc.measureSizeCache objectForKey:skey];
    if (cached) {
      uint64_t packed = cached.unsignedLongLongValue;
      *ow = (int32_t)(uint32_t)(packed >> 32);
      *oh = (int32_t)(uint32_t)(packed & 0xFFFFFFFFULL);
      return AM_OK;
    }
  }
  NSDictionary<NSAttributedStringKey, id> *attrs =
      measureAttrsFor(vc, fid, fw, fs);
  UIFont *font = attrs[NSFontAttributeName];
  CGRect r =
      [x boundingRectWithSize:CGSizeMake(MAX(1, pt(mw)), CGFLOAT_MAX)
                      options:NSStringDrawingUsesLineFragmentOrigin |
                              NSStringDrawingUsesFontLeading
                   attributes:attrs
                      context:nil];
  CGFloat lh = font.lineHeight;
  if (ml && r.size.height > lh * ml)
    r.size.height = lh * ml;
  int32_t rw = MIN(mw, q4(ceil(r.size.width)));
  int32_t rh = q4(ceil(r.size.height));
  *ow = rw;
  *oh = rh;
  if (skey) {
    uint64_t packed = ((uint64_t)(uint32_t)rw << 32) | (uint32_t)rh;
    [vc.measureSizeCache setObject:@(packed) forKey:skey];
  }
  return AM_OK;
}

AMUIKitOps am_uikit_host_ops(void) {
  AMUIKitOps o;
  am_memset(&o, 0, sizeof(o));
  o.reset_all = ui_reset;
  o.create_view = ui_create;
  o.destroy_view = ui_destroy;
  o.set_root = ui_root;
  o.insert_child = ui_insert;
  o.remove_child = ui_remove;
  o.move_child = ui_move;
  o.set_frame = ui_frame;
  o.set_prop_i32 = ui_i32;
  o.set_prop_str = ui_str;
  o.unset_prop = ui_unset;
  o.bind_tap = ui_tap;
  o.measure_text = ui_measure;
  o.bind_event = ui_bind;
  o.present_stack = ui_present;
  o.list_window = ui_window;
  o.scroll_to = ui_scroll;
  return o;
}
