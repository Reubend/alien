package com.alien.touch.sdk;

import android.animation.Animator;
import android.animation.AnimatorListenerAdapter;
import android.animation.ValueAnimator;
import android.app.Dialog;
import android.content.Context;
import android.content.DialogInterface;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.view.Gravity;
import android.view.KeyEvent;
import android.view.View;
import android.view.ViewGroup;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.widget.ScrollView;

import com.alien.touch.AlienNavTransition;
import com.alien.touch.AlienViewBackend;
import com.alien.touch.AlienViewBackend.PresentationEntry;
import com.alien.touch.AmProtocol;
import com.alien.touch.sdk.AndroidViewTypes.NodeRecord;

import java.util.ArrayList;
import java.util.List;

/**
 * Package-private modal stack, bottom-sheet Dialog, and navigation transition
 * overlay controller for AndroidViewBackend.
 */
final class AndroidViewModalPresenter {

    private static final PresentationEntry[] EMPTY_PRESENTATIONS = new PresentationEntry[0];

    interface Host {
        int q4ToPx(int q4);
        int profile();
        long activeRootId();
        AmProtocol.LongObjMap<NodeRecord> nodes();
        AlienViewBackend.DismissModalListener dismissModalListener();
    }

    private final Context context;
    private final FrameLayout rootContainer;
    private final FrameLayout mainLayer;
    private final FrameLayout modalLayer;
    private final FrameLayout transitionOverlayLayer;
    private final Host host;

    private final List<Dialog> activeSheetDialogs = new ArrayList<Dialog>();
    private PresentationEntry[] activePresentations = EMPTY_PRESENTATIONS;
    private int currentModalDepth = 0;
    private AlienNavTransition.TransitionPlan pendingTransitionPlan = AlienNavTransition.TransitionPlan.SNAP_NONE;
    private Bitmap pendingTransitionBitmap;
    private ValueAnimator activeTransitionAnimator;
    private long pendingFocusRootId = 0L;
    private boolean suppressNextTransition = true;

    AndroidViewModalPresenter(Context context, FrameLayout rootContainer,
                              FrameLayout mainLayer, FrameLayout modalLayer,
                              FrameLayout transitionOverlayLayer, Host host) {
        this.context = context;
        this.rootContainer = rootContainer;
        this.mainLayer = mainLayer;
        this.modalLayer = modalLayer;
        this.transitionOverlayLayer = transitionOverlayLayer;
        this.host = host;
    }

    int getCurrentModalDepth() {
        return currentModalDepth;
    }

    long consumePendingFocusRootId() {
        long id = pendingFocusRootId;
        pendingFocusRootId = 0L;
        return id;
    }

    void cancelNavTransitionOverlay() {
        if (activeTransitionAnimator != null) {
            ValueAnimator a = activeTransitionAnimator;
            activeTransitionAnimator = null;
            a.cancel();
        }
        if (pendingTransitionBitmap != null) {
            if (!pendingTransitionBitmap.isRecycled()) {
                pendingTransitionBitmap.recycle();
            }
            pendingTransitionBitmap = null;
        }
        pendingTransitionPlan = AlienNavTransition.TransitionPlan.SNAP_NONE;
        transitionOverlayLayer.removeAllViews();
        transitionOverlayLayer.setVisibility(View.GONE);
    }

    void onCandidateAborted() {
        cancelNavTransitionOverlay();
        pendingFocusRootId = 0L;
    }

    boolean handleBackPressed() {
        if (activePresentations.length == 0) {
            return false;
        }
        int topIdx = activePresentations.length - 1;
        PresentationEntry top = activePresentations[topIdx];
        AlienViewBackend.DismissModalListener dismissModalListener = host.dismissModalListener();
        if (dismissModalListener != null) {
            NodeRecord rec = host.nodes().get(top.rootNodeId);
            long handlerId = (rec != null) ? rec.dismissHandlerId : 0L;
            long epoch = (rec != null) ? rec.dismissViewEpoch : 1L;
            dismissModalListener.onDismissModal(top.rootNodeId, handlerId, topIdx, epoch);
        }
        return true;
    }

    void detachModalLayer() {
        int count = modalLayer.getChildCount();
        for (int i = 0; i < count; i++) {
            View child = modalLayer.getChildAt(i);
            if (child instanceof ViewGroup) {
                ((ViewGroup) child).removeAllViews();
            }
        }
        for (Dialog dlg : activeSheetDialogs) {
            try { dlg.dismiss(); } catch (RuntimeException ignored) {}
        }
        activeSheetDialogs.clear();
        modalLayer.removeAllViews();
    }

    void clearModalStack() {
        detachModalLayer();
        modalLayer.setVisibility(View.GONE);
        activePresentations = EMPTY_PRESENTATIONS;
        currentModalDepth = 0;
        suppressNextTransition = true;
    }

    void onCommitPublished() {
        suppressNextTransition = false;
    }

    private AlienNavTransition.TransitionPlan defaultSlideIfUnset(PresentationEntry[] entries,
                                                                  AlienNavTransition.TransitionPlan transition) {
        if (suppressNextTransition || (transition != null && transition.isAnimated())) {
            return transition;
        }
        if (entries == null || !ValueAnimator.areAnimatorsEnabled()) {
            return transition;
        }
        PresentationEntry[] prev = activePresentations;
        int oldLen = prev.length;
        int newLen = entries.length;
        if (newLen == oldLen + 1) {
            for (int i = 0; i < oldLen; i++) {
                if (prev[i].presKind != AmProtocol.PRES_NAV
                        || prev[i].screenId != entries[i].screenId
                        || prev[i].rootNodeId != entries[i].rootNodeId) {
                    return transition;
                }
            }
            PresentationEntry entering = entries[oldLen];
            if (entering.presKind != AmProtocol.PRES_NAV) return transition;
            NodeRecord rec = host.nodes().get(entering.rootNodeId);
            if (rec != null && rec.hasNavTransition) return transition;
            long outgoing = (oldLen > 0) ? prev[oldLen - 1].rootNodeId : host.activeRootId();
            return new AlienNavTransition.TransitionPlan(
                AlienNavTransition.Kind.PUSH, AlienNavTransition.STYLE_SLIDE, outgoing, entering.rootNodeId);
        }
        if (oldLen == newLen + 1) {
            for (int i = 0; i < newLen; i++) {
                if (prev[i].presKind != AmProtocol.PRES_NAV
                        || prev[i].screenId != entries[i].screenId
                        || prev[i].rootNodeId != entries[i].rootNodeId) {
                    return transition;
                }
            }
            PresentationEntry departing = prev[oldLen - 1];
            if (departing.presKind != AmProtocol.PRES_NAV) return transition;
            NodeRecord rec = host.nodes().get(departing.rootNodeId);
            if (rec != null && rec.hasNavTransition) return transition;
            long dest = (newLen > 0) ? entries[newLen - 1].rootNodeId : host.activeRootId();
            return new AlienNavTransition.TransitionPlan(
                AlienNavTransition.Kind.POP, AlienNavTransition.STYLE_SLIDE, departing.rootNodeId, dest);
        }
        return transition;
    }

    void presentStackWithTransition(PresentationEntry[] entries,
                                    AlienNavTransition.TransitionPlan transition) {
        cancelNavTransitionOverlay();
        AlienNavTransition.TransitionPlan effective = defaultSlideIfUnset(entries, transition);
        boolean animated = (effective != null && effective.isAnimated()
            && ValueAnimator.areAnimatorsEnabled());
        if (animated) {
            View outgoing = resolveOutgoingTransitionView(effective.outgoingRootId);
            if (outgoing != null) {
                int w = outgoing.getWidth();
                int h = outgoing.getHeight();
                if (AlienNavTransition.canAllocateOverlay(w, h)) {
                    try {
                        Bitmap snap = Bitmap.createBitmap(w, h, Bitmap.Config.ARGB_8888);
                        Canvas c = new Canvas(snap);
                        outgoing.draw(c);
                        pendingTransitionBitmap = snap;
                        pendingTransitionPlan = effective;
                    } catch (RuntimeException | OutOfMemoryError ignored) {
                        pendingTransitionBitmap = null;
                        pendingTransitionPlan = AlienNavTransition.TransitionPlan.SNAP_NONE;
                    }
                }
            }
        }
        presentStackEntries(entries);
        updateCoveredLayerAccessibility(entries);
        if (entries != null && entries.length > 0) {
            pendingFocusRootId = entries[entries.length - 1].rootNodeId;
        } else {
            pendingFocusRootId = host.activeRootId();
        }
    }

    private View resolveOutgoingTransitionView(long outgoingRootId) {
        if (outgoingRootId == 0L) return null;
        NodeRecord rec = host.nodes().get(outgoingRootId);
        return (rec != null) ? rec.view : null;
    }

    private void updateCoveredLayerAccessibility(PresentationEntry[] entries) {
        if (host.profile() != AmProtocol.PROFILE_WAVE3_V1) return;
        boolean covered = (entries != null && entries.length > 0);
        mainLayer.setImportantForAccessibility(covered
            ? View.IMPORTANT_FOR_ACCESSIBILITY_NO_HIDE_DESCENDANTS
            : View.IMPORTANT_FOR_ACCESSIBILITY_AUTO);
        int modalChildren = modalLayer.getChildCount();
        for (int i = 0; i < modalChildren; i++) {
            View child = modalLayer.getChildAt(i);
            boolean top = (i == modalChildren - 1);
            child.setImportantForAccessibility(top
                ? View.IMPORTANT_FOR_ACCESSIBILITY_AUTO
                : View.IMPORTANT_FOR_ACCESSIBILITY_NO_HIDE_DESCENDANTS);
        }
    }

    void presentStackEntries(PresentationEntry[] entries) {
        int prevDepth = activePresentations.length;
        detachModalLayer();
        if (entries == null || entries.length == 0) {
            activePresentations = EMPTY_PRESENTATIONS;
            currentModalDepth = 0;
            modalLayer.setVisibility(View.GONE);
            return;
        }
        activePresentations = entries.clone();
        currentModalDepth = entries.length;
        modalLayer.setVisibility(View.VISIBLE);
        final AmProtocol.LongObjMap<NodeRecord> nodes = host.nodes();
        for (int i = 0; i < entries.length; i++) {
            final PresentationEntry entry = entries[i];
            final int resultingDepth = i;
            FrameLayout scrim = new FrameLayout(context);
            scrim.setBackgroundColor(entry.presKind == AmProtocol.PRES_NAV
                ? Color.WHITE : 0x66000000);
            scrim.setClickable(true);
            scrim.setOnClickListener(new View.OnClickListener() {
                @Override
                public void onClick(View view) {
                    AlienViewBackend.DismissModalListener dismissModalListener = host.dismissModalListener();
                    if (entry.presKind != AmProtocol.PRES_NAV && dismissModalListener != null) {
                        NodeRecord rec = nodes.get(entry.rootNodeId);
                        long h = (rec != null) ? rec.dismissHandlerId : 0L;
                        long ep = (rec != null) ? rec.dismissViewEpoch : 1L;
                        dismissModalListener.onDismissModal(
                            entry.rootNodeId, h, resultingDepth, ep);
                    }
                }
            });
            NodeRecord screenRec = nodes.get(entry.rootNodeId);
            if (entry.presKind == AmProtocol.PRES_SHEET && screenRec != null) {
                /* Pure-View bottom-sheet Dialog (zero Material dep, ALIEN-UI-DESIGN §2.2.G):
                 * wraps sheet root in ScrollView for 100% reachability at medium & large detents
                 * and intercepts Back/scrim without pre-dismissing. */
                final View screenRoot = screenRec.view;
                if (screenRoot.getParent() instanceof ViewGroup) {
                    ((ViewGroup) screenRoot.getParent()).removeView(screenRoot);
                }
                final Dialog dlg = new Dialog(context, android.R.style.Theme_Translucent_NoTitleBar);
                FrameLayout sheetScrim = new FrameLayout(context);
                sheetScrim.setBackgroundColor(0x66000000);
                sheetScrim.setOnClickListener(new View.OnClickListener() {
                    @Override
                    public void onClick(View view) {
                        AlienViewBackend.DismissModalListener dismissModalListener = host.dismissModalListener();
                        if (dismissModalListener != null) {
                            NodeRecord rec = nodes.get(entry.rootNodeId);
                            long h = (rec != null) ? rec.dismissHandlerId : 0L;
                            long ep = (rec != null) ? rec.dismissViewEpoch : 1L;
                            dismissModalListener.onDismissModal(entry.rootNodeId, h, resultingDepth, ep);
                        }
                    }
                });
                ScrollView sheetScroll = new ScrollView(context);
                sheetScroll.setBackgroundColor(Color.WHITE);
                sheetScroll.addView(screenRoot);
                int sheetH = (screenRec.sheetDetent == AmProtocol.SHEET_DETENT_MEDIUM)
                    ? Math.max(1, (int) (rootContainer.getHeight() * 0.5f))
                    : ViewGroup.LayoutParams.MATCH_PARENT;
                FrameLayout.LayoutParams slp = new FrameLayout.LayoutParams(
                    ViewGroup.LayoutParams.MATCH_PARENT, sheetH, Gravity.BOTTOM);
                if (screenRec.sheetDetent == AmProtocol.SHEET_DETENT_LARGE) {
                    slp.topMargin = host.q4ToPx(AmProtocol.AM_SHEET_TOP_MARGIN_Q4);
                }
                sheetScrim.addView(sheetScroll, slp);
                dlg.setContentView(sheetScrim);
                dlg.setCancelable(false);
                dlg.setOnKeyListener(new DialogInterface.OnKeyListener() {
                    @Override
                    public boolean onKey(DialogInterface di, int keyCode, KeyEvent event) {
                        if (keyCode == KeyEvent.KEYCODE_BACK && event.getAction() == KeyEvent.ACTION_UP) {
                            AlienViewBackend.DismissModalListener dismissModalListener = host.dismissModalListener();
                            if (dismissModalListener != null) {
                                NodeRecord rec = nodes.get(entry.rootNodeId);
                                long h = (rec != null) ? rec.dismissHandlerId : 0L;
                                long ep = (rec != null) ? rec.dismissViewEpoch : 1L;
                                dismissModalListener.onDismissModal(entry.rootNodeId, h, resultingDepth, ep);
                            }
                            return true;
                        }
                        return false;
                    }
                });
                dlg.show();
                if (!suppressNextTransition && i == entries.length - 1 && entries.length > prevDepth
                        && ValueAnimator.areAnimatorsEnabled()) {
                    float slideY = (sheetH > 0) ? (float) sheetH : Math.max(320f, (float) rootContainer.getHeight() * 0.5f);
                    sheetScroll.setTranslationY(slideY);
                    sheetScrim.setAlpha(0f);
                    sheetScrim.animate().alpha(1f).setDuration(220L).start();
                    sheetScroll.animate().translationY(0f).setDuration(280L).start();
                }
                activeSheetDialogs.add(dlg);
                continue;
            }
            if (screenRec != null) {
                View screenRoot = screenRec.view;
                if (screenRoot.getParent() instanceof ViewGroup) {
                    ((ViewGroup) screenRoot.getParent()).removeView(screenRoot);
                }
                scrim.addView(screenRoot);
                if (!suppressNextTransition && entry.presKind == AmProtocol.PRES_ALERT
                        && i == entries.length - 1 && entries.length > prevDepth
                        && ValueAnimator.areAnimatorsEnabled()
                        && screenRec.scaleQ8 == 256 && screenRec.translateXQ4 == 0
                        && screenRec.translateYQ4 == 0 && screenRec.rotateQ4 == 0
                        && screenRec.transformAnimator == null) {
                    scrim.setAlpha(0f);
                    scrim.animate().alpha(1f).setDuration(200L).start();
                    AndroidViewChromeStyle.startFeedbackScale(screenRec, 0.92f, 200L);
                }
            }
            modalLayer.addView(scrim, new FrameLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
        }
    }

    void launchPendingNavTransitionOverlay() {
        final Bitmap snap = pendingTransitionBitmap;
        final AlienNavTransition.TransitionPlan plan = pendingTransitionPlan;
        pendingTransitionBitmap = null;
        pendingTransitionPlan = AlienNavTransition.TransitionPlan.SNAP_NONE;
        if (snap == null || snap.isRecycled() || plan == null || !plan.isAnimated()
                || !ValueAnimator.areAnimatorsEnabled()) {
            if (snap != null && !snap.isRecycled()) snap.recycle();
            return;
        }
        final ImageView overlay = new ImageView(context);
        overlay.setImageBitmap(snap);
        overlay.setScaleType(ImageView.ScaleType.FIT_XY);
        overlay.setClickable(false);
        overlay.setFocusable(false);
        overlay.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_NO);
        transitionOverlayLayer.removeAllViews();
        transitionOverlayLayer.addView(overlay, new FrameLayout.LayoutParams(
            ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
        transitionOverlayLayer.setVisibility(View.VISIBLE);

        final float widthPx = (float) rootContainer.getWidth();
        final float shiftPx = (plan.style == AlienNavTransition.STYLE_SLIDE)
            ? ((plan.kind == AlienNavTransition.Kind.PUSH ? -0.18f : 0.28f) * widthPx)
            : 0f;
        final View enteringTarget = (modalLayer.getVisibility() == View.VISIBLE && modalLayer.getChildCount() > 0)
            ? modalLayer.getChildAt(modalLayer.getChildCount() - 1)
            : mainLayer;
        final float enterStartPx = (plan.style == AlienNavTransition.STYLE_SLIDE)
            ? ((plan.kind == AlienNavTransition.Kind.PUSH ? 0.28f : -0.12f) * widthPx)
            : 0f;
        if (enteringTarget != null) {
            if (enterStartPx != 0f) enteringTarget.setTranslationX(enterStartPx);
            if (plan.style == AlienNavTransition.STYLE_FADE || plan.kind == AlienNavTransition.Kind.PUSH) {
                enteringTarget.setAlpha(0.0f);
            }
        }
        ValueAnimator va = ValueAnimator.ofFloat(0f, 1f);
        va.setDuration(plan.kind == AlienNavTransition.Kind.PUSH ? 280L : 220L);
        va.addUpdateListener(new ValueAnimator.AnimatorUpdateListener() {
            @Override
            public void onAnimationUpdate(ValueAnimator anim) {
                float raw = ((Float) anim.getAnimatedValue()).floatValue();
                /* Smooth cubic decelerate matching Material 3 Emphasized feel. */
                float inv = 1.0f - raw;
                float u = 1.0f - inv * inv * inv;
                overlay.setAlpha(1.0f - u);
                if (shiftPx != 0f) {
                    overlay.setTranslationX(shiftPx * u);
                }
                if (enteringTarget != null) {
                    if (enterStartPx != 0f) enteringTarget.setTranslationX(enterStartPx * (1.0f - u));
                    if (plan.style == AlienNavTransition.STYLE_FADE || plan.kind == AlienNavTransition.Kind.PUSH) {
                        enteringTarget.setAlpha(u);
                    }
                }
            }
        });
        va.addListener(new AnimatorListenerAdapter() {
            @Override
            public void onAnimationEnd(Animator animation) {
                if (activeTransitionAnimator == animation) {
                    activeTransitionAnimator = null;
                }
                if (enteringTarget != null) {
                    enteringTarget.setTranslationX(0f);
                    enteringTarget.setAlpha(1.0f);
                }
                transitionOverlayLayer.removeAllViews();
                transitionOverlayLayer.setVisibility(View.GONE);
                overlay.setImageDrawable(null);
                if (!snap.isRecycled()) {
                    snap.recycle();
                }
            }
        });
        activeTransitionAnimator = va;
        va.start();
    }
}
