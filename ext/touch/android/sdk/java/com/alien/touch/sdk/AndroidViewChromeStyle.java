package com.alien.touch.sdk;

import android.animation.Animator;
import android.animation.AnimatorListenerAdapter;
import android.animation.ValueAnimator;
import android.content.Context;
import android.content.res.ColorStateList;
import android.graphics.Color;
import android.graphics.drawable.ColorDrawable;
import android.graphics.drawable.GradientDrawable;
import android.os.Handler;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.ViewGroup;
import android.view.ViewOutlineProvider;
import android.view.accessibility.AccessibilityNodeInfo;
import android.widget.EditText;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.widget.ProgressBar;
import android.widget.TextView;

import com.alien.touch.AlienAccessibility;
import com.alien.touch.AlienGestureClassifier;
import com.alien.touch.AlienViewBackend;
import com.alien.touch.AmProtocol;
import com.alien.touch.sdk.AndroidViewTypes.NodeRecord;
import com.alien.touch.sdk.AndroidViewTypes.PooledButton;
import com.alien.touch.sdk.AndroidViewTypes.PooledTextView;
import com.alien.touch.sdk.AndroidViewTypes.RoundRectOutlineProvider;
import com.alien.touch.sdk.AndroidViewTypes.TextFieldState;

/**
 * Package-private Material 3 chrome styling, background/clip, compositor transform
 * animation, accessibility, and Wave 3 gesture wiring for AndroidViewBackend.
 */
final class AndroidViewChromeStyle {

    private AndroidViewChromeStyle() {}

    interface ThemeSyncCallback {
        void onRootTheme(boolean dark);
    }

    interface GestureHost {
        int pxToQ4(int px);
        Handler uiHandler();
        AmProtocol.LongObjMap<NodeRecord> nodes();
        AlienViewBackend.LongPressListener longPressListener();
        AlienViewBackend.SwipeListener swipeListener();
        AlienViewBackend.RefreshListener refreshListener();
    }

    private static NodeRecord findRecordByView(AmProtocol.LongObjMap<NodeRecord> nodes, View target) {
        if (nodes == null || target == null) return null;
        int cap = nodes.capacity();
        for (int i = 0; i < cap; i++) {
            if (!nodes.isSlotOccupied(i)) continue;
            NodeRecord cand = nodes.valueAt(i);
            if (cand != null && cand.view == target) {
                return cand;
            }
        }
        return null;
    }

    private static void tintM3View(View c, int color, ColorStateList tintList,
                                   AmProtocol.LongObjMap<NodeRecord> nodes) {
        if (c instanceof PooledTextView) {
            ((PooledTextView) c).applyColor(color);
        } else if (c instanceof PooledButton) {
            ((PooledButton) c).applyColor(color);
        } else if (c instanceof TextView) {
            TextView tv = (TextView) c;
            ColorStateList cur = tv.getTextColors();
            if (cur == null || cur.isStateful() || cur.getDefaultColor() != color) {
                tv.setTextColor(color);
            }
        } else if (c instanceof ImageView) {
            NodeRecord childRec = findRecordByView(nodes, c);
            if (childRec == null || childRec.isIcon) {
                ImageView iv = (ImageView) c;
                if (iv.getColorFilter() != null) {
                    iv.clearColorFilter();
                }
                if (iv.getImageTintList() != tintList) {
                    if (childRec != null) {
                        AndroidViewTypes.setNodeImageTint(childRec, tintList);
                    } else {
                        iv.setImageTintList(tintList);
                    }
                }
            }
        }
    }

    static void tintM3Children(View v, int color, ColorStateList tintList,
                               AmProtocol.LongObjMap<NodeRecord> nodes) {
        if (v instanceof TextView || v instanceof ImageView) {
            tintM3View(v, color, tintList, nodes);
            return;
        }
        if (v instanceof ViewGroup) {
            ViewGroup vg = (ViewGroup) v;
            for (int i = 0; i < vg.getChildCount(); i++) {
                View c = vg.getChildAt(i);
                tintM3View(c, color, tintList, nodes);
                if (c instanceof ViewGroup) {
                    tintM3Children(c, color, tintList, nodes);
                }
            }
        }
    }

    private static void restoreM3ViewColor(View c, NodeRecord childRec) {
        if (c instanceof ImageView) {
            ImageView iv = (ImageView) c;
            if (childRec != null && childRec.isIcon && childRec.hasFgColor) {
                AndroidViewTypes.setNodeImageTint(childRec, ColorStateList.valueOf(childRec.fgColorArgb));
            } else {
                ColorStateList cur = iv.getImageTintList();
                if (cur == AndroidViewTypes.M3_TINT_DARK || cur == AndroidViewTypes.M3_TINT_LIGHT) {
                    if (childRec != null) {
                        AndroidViewTypes.setNodeImageTint(childRec, null);
                    } else {
                        iv.setImageTintList(null);
                    }
                }
            }
        } else if (c instanceof PooledTextView) {
            ((PooledTextView) c).applyColor(
                (childRec != null && childRec.hasFgColor) ? childRec.fgColorArgb : Color.BLACK);
        } else if (c instanceof PooledButton) {
            if (childRec != null && childRec.hasFgColor) {
                ((PooledButton) c).applyColor(childRec.fgColorArgb);
            } else {
                ((PooledButton) c).resetDefaultColor();
            }
        } else if (c instanceof TextView) {
            ((TextView) c).setTextColor(
                (childRec != null && childRec.hasFgColor) ? childRec.fgColorArgb : Color.BLACK);
        }
    }

    static void clearM3ChildTints(View v, AmProtocol.LongObjMap<NodeRecord> nodes) {
        if (v instanceof TextView || v instanceof ImageView) {
            restoreM3ViewColor(v, findRecordByView(nodes, v));
            return;
        }
        if (!(v instanceof ViewGroup)) {
            return;
        }
        /* Restore child TextView/ImageView overwritten by tintM3Children back to its own
         * app-authored fgColorArgb (or default) while skipping surviving nested tinted chrome. */
        ViewGroup vg = (ViewGroup) v;
        for (int i = 0; i < vg.getChildCount(); i++) {
            View c = vg.getChildAt(i);
            NodeRecord childRec = findRecordByView(nodes, c);
            if (childRec != null && AndroidViewTypes.isTintedChromeRole(childRec.chromeRole)) {
                continue;
            }
            restoreM3ViewColor(c, childRec);
            if (c instanceof ViewGroup) {
                clearM3ChildTints(c, nodes);
            }
        }
    }

    static boolean chromeOwnsElevation(String role) {
        return "chrome:nav".equals(role)
            || "chrome:tabbar".equals(role)
            || "chrome:fab".equals(role)
            || "chrome:card".equals(role)
            || "chrome:glass_pill".equals(role)
            || "chrome:heart_burst".equals(role);
    }

    static void restoreAppChromeProps(NodeRecord rec, String oldRole) {
        rec.hasBgColor = rec.appHasBgColor;
        rec.bgColor = rec.appBgColor;
        rec.hasRadius = rec.appHasRadius;
        rec.radiusPx = rec.appRadiusPx;
        rec.hasBorderWidth = rec.appHasBorderWidth;
        rec.borderWidthPx = rec.appBorderWidthPx;
        rec.hasBorderColor = rec.appHasBorderColor;
        rec.borderColor = rec.appBorderColor;
        if (chromeOwnsElevation(oldRole)) {
            View v = rec.view;
            if (rec.hasAppZIndex) {
                v.setElevation(v instanceof PooledButton ? ((PooledButton) v).defaultElevation : 0f);
                v.setZ((float) rec.appZIndex);
                updateZDirty(rec);
            } else {
                setChromeElevation(rec, v instanceof PooledButton ? ((PooledButton) v).defaultElevation : 0f);
            }
        }
    }

    static boolean chromeOwnsRadius(String role) {
        return "chrome:tab_active".equals(role)
            || "chrome:chip".equals(role)
            || "chrome:chip_active".equals(role)
            || "chrome:fab".equals(role)
            || "chrome:card".equals(role);
    }

    static boolean chromeOwnsBorder(String role) {
        return "chrome:chip".equals(role)
            || "chrome:chip_active".equals(role)
            || "chrome:card".equals(role)
            || "chrome:glass_pill".equals(role);
    }

    /** Apply M3 chrome role styling; returns true when background/clip props changed and need flushing. */
    static boolean applyChromeRole(NodeRecord rec, String role, boolean isDarkSurface,
                                   float density, ThemeSyncCallback themeSync,
                                   AmProtocol.LongObjMap<NodeRecord> nodes) {
        rec.chromeRole = role;
        View v = rec.view;
        if ("chrome:root".equals(role)) {
            if (rec.hasBgColor) {
                boolean dark = AndroidViewTypes.argbIsDark(rec.bgColor);
                themeSync.onRootTheme(dark);
                /* Native Material 3 Surface canvas (#FEF7FF light / #141218 dark). */
                rec.bgColor = dark ? 0xFF141218 : 0xFFFEF7FF;
                return true;
            }
            return false;
        } else if ("chrome:nav".equals(role)) {
            /* Material 3 TopAppBar tonal surface */
            rec.hasBgColor = true;
            rec.bgColor = isDarkSurface ? 0xFF141218 : 0xFFFEF7FF;
            setChromeElevation(rec, 0f);
            return true;
        } else if ("chrome:tabbar".equals(role)) {
            /* Material 3 NavigationBar SurfaceContainer */
            rec.hasBgColor = true;
            rec.bgColor = isDarkSurface ? 0xFF211F26 : 0xFFF3EDF7;
            setChromeElevation(rec, 3f * density);
            return true;
        } else if ("chrome:tab_active".equals(role)) {
            /* Material 3 Active Indicator Stadium Pill (64x32dp lavender container) */
            rec.hasBgColor = true;
            rec.bgColor = isDarkSurface ? 0xFF4A4458 : 0xFFE8DEF8;
            rec.hasRadius = true;
            rec.radiusPx = 16f * density;
            tintM3Children(v, isDarkSurface ? 0xFFE8DEF8 : 0xFF1D192B,
                isDarkSurface ? AndroidViewTypes.M3_TINT_DARK : AndroidViewTypes.M3_TINT_LIGHT, nodes);
            return true;
        } else if ("chrome:chip".equals(role)) {
            /* Material 3 Outlined FilterChip (8dp M3 corners, 1dp outline) */
            rec.hasBgColor = true;
            rec.bgColor = isDarkSurface ? 0xFF141218 : 0xFFFEF7FF;
            rec.hasRadius = true;
            rec.radiusPx = 8f * density;
            rec.hasBorderWidth = true;
            rec.borderWidthPx = Math.max(1, (int) Math.round(1.0 * density));
            rec.hasBorderColor = true;
            rec.borderColor = isDarkSurface ? 0xFF938F99 : 0xFF79747E;
            return true;
        } else if ("chrome:chip_active".equals(role)) {
            /* Material 3 Selected FilterChip (Secondary Container tonal fill, 8dp corners) */
            rec.hasBgColor = true;
            rec.bgColor = isDarkSurface ? 0xFF4A4458 : 0xFFE8DEF8;
            rec.hasRadius = true;
            rec.radiusPx = 8f * density;
            rec.hasBorderWidth = false;
            rec.borderWidthPx = 0;
            tintM3Children(v, isDarkSurface ? 0xFFE8DEF8 : 0xFF1D192B,
                isDarkSurface ? AndroidViewTypes.M3_TINT_DARK : AndroidViewTypes.M3_TINT_LIGHT, nodes);
            return true;
        } else if ("chrome:action_btn".equals(role)) {
            /* Material 3 Tonal IconButton */
            rec.hasBgColor = true;
            rec.bgColor = isDarkSurface ? 0xFF332D41 : 0xFFE8DEF8;
            tintM3Children(v, isDarkSurface ? 0xFFE8DEF8 : 0xFF1D192B,
                isDarkSurface ? AndroidViewTypes.M3_TINT_DARK : AndroidViewTypes.M3_TINT_LIGHT, nodes);
            return true;
        } else if ("chrome:fab".equals(role)) {
            /* Material 3 Primary Container Floating Action Button (16dp squircle) */
            rec.hasBgColor = true;
            rec.bgColor = isDarkSurface ? 0xFF4F378B : 0xFFEADDFF;
            rec.hasRadius = true;
            rec.radiusPx = 16f * density;
            setChromeElevation(rec, 6f * density);
            return true;
        } else if ("chrome:card".equals(role)) {
            /* Material 3 Elevated / Outlined Card (SurfaceContainerLow + 16dp corners) */
            rec.hasBgColor = true;
            rec.bgColor = isDarkSurface ? 0xFF211F26 : 0xFFF7F2FA;
            rec.hasRadius = true;
            rec.radiusPx = 16f * density;
            rec.hasBorderWidth = true;
            rec.borderWidthPx = Math.max(1, (int) Math.round(0.75 * density));
            rec.hasBorderColor = true;
            rec.borderColor = isDarkSurface ? 0xFF49454F : 0xFFCAC4D0;
            setChromeElevation(rec, 1.5f * density);
            return true;
        } else if ("chrome:glass_pill".equals(role)) {
            rec.hasBgColor = true;
            rec.bgColor = 0xD91D1B20;
            rec.hasBorderWidth = true;
            rec.borderWidthPx = Math.max(1, (int) Math.round(0.75 * density));
            rec.hasBorderColor = true;
            rec.borderColor = 0x40FFFFFF;
            setChromeElevation(rec, 4f * density);
            return true;
        } else if ("chrome:heart_burst".equals(role)) {
            setChromeElevation(rec, 8f * density);
            return false;
        }
        return false;
    }

    static void setChromeElevation(NodeRecord rec, float elevation) {
        rec.view.setElevation(elevation);
        updateZDirty(rec);
    }

    static void updateZDirty(NodeRecord rec) {
        View v = rec.view;
        PooledButton button = v instanceof PooledButton ? (PooledButton) v : null;
        rec.setDirty(AndroidViewTypes.DIRTY_Z,
            v.getElevation() != (button != null ? button.defaultElevation : 0f)
            || v.getTranslationZ() != (button != null ? button.defaultTranslationZ : 0f));
    }

    static boolean usesRoundedClip(NodeRecord rec) {
        return rec.view instanceof ImageView
            || "chrome:glass_pill".equals(rec.chromeRole)
            || "chrome:card".equals(rec.chromeRole);
    }

    static void applyRoundedClip(NodeRecord rec, AndroidViewTypes.ViewPool pool) {
        final float rad = (rec.hasRadius && rec.radiusPx > 0f && usesRoundedClip(rec)) ? rec.radiusPx : 0f;
        if (rad == rec.appliedClipRadius) {
            return;
        }
        if (rad > 0f) {
            ViewOutlineProvider existing = rec.view.getOutlineProvider();
            if (existing instanceof RoundRectOutlineProvider) {
                ((RoundRectOutlineProvider) existing).radius = rad;
                rec.view.invalidateOutline();
            } else {
                RoundRectOutlineProvider provider = (pool != null)
                    ? pool.obtainOutlineProvider(rad)
                    : new RoundRectOutlineProvider(rad);
                rec.view.setOutlineProvider(provider);
            }
            rec.view.setClipToOutline(true);
            rec.dirtyFlags |= AndroidViewTypes.DIRTY_OUTLINE;
            rec.appliedClipRadius = rad;
        } else {
            ViewOutlineProvider existing = rec.view.getOutlineProvider();
            if ((rec.dirtyFlags & AndroidViewTypes.DIRTY_GROUP_CLIP) != 0) {
                rec.view.setOutlineProvider(ViewOutlineProvider.BOUNDS);
                rec.view.setClipToOutline(true);
                rec.dirtyFlags |= AndroidViewTypes.DIRTY_OUTLINE;
            } else if (existing instanceof RoundRectOutlineProvider || rec.appliedClipRadius > 0f) {
                rec.view.setOutlineProvider(ViewOutlineProvider.BACKGROUND);
                rec.view.setClipToOutline(false);
                rec.dirtyFlags &= ~AndroidViewTypes.DIRTY_OUTLINE;
            }
            if (pool != null && existing instanceof RoundRectOutlineProvider) {
                pool.recycleOutlineProvider((RoundRectOutlineProvider) existing);
            }
            rec.appliedClipRadius = 0f;
        }
    }

    static void applyBackground(NodeRecord rec, AndroidViewTypes.ViewPool pool) {
        rec.bgDirty = false;
        final float rad = (rec.hasRadius && rec.radiusPx > 0f) ? rec.radiusPx : 0f;
        final int bw = (rec.hasBorderWidth && rec.borderWidthPx > 0) ? rec.borderWidthPx : 0;
        if (!rec.hasBgColor && rad == 0f && bw == 0) {
            if (rec.bgDrawable != null || rec.appliedBgMode != AndroidViewTypes.BG_MODE_NONE) {
                GradientDrawable old = rec.bgDrawable;
                rec.bgDrawable = null;
                rec.appliedBgMode = AndroidViewTypes.BG_MODE_NONE;
                rec.appliedBgColor = 0;
                rec.appliedBgRadius = -1f;
                rec.appliedBorderW = -1;
                rec.appliedBorderColor = 0;
                rec.view.setBackground(null);
                if (old != null && pool != null) {
                    pool.recycleBgDrawable(old);
                }
                rec.setDirty(AndroidViewTypes.DIRTY_BACKGROUND, rec.view instanceof PooledButton
                    && ((PooledButton) rec.view).defaultBackground != null);
            }
            applyRoundedClip(rec, pool);
            return;
        }
        final int bg = rec.hasBgColor ? rec.bgColor : Color.TRANSPARENT;
        /* Solid-rect fast path: use View.setBackgroundColor(bg) instead of allocating/binding a GradientDrawable. */
        if (rad == 0f && bw == 0) {
            if (rec.appliedBgMode == AndroidViewTypes.BG_MODE_SOLID && rec.appliedBgColor == bg) {
                applyRoundedClip(rec, pool);
                return;
            }
            GradientDrawable old = rec.bgDrawable;
            rec.bgDrawable = null;
            /* Never mutate a PooledButton's themed ColorDrawable defaultBackground in place. */
            if (rec.view instanceof PooledButton) {
                android.graphics.drawable.Drawable defBg = ((PooledButton) rec.view).defaultBackground;
                if (defBg instanceof ColorDrawable && rec.view.getBackground() == defBg) {
                    rec.view.setBackground(null);
                }
            }
            rec.view.setBackgroundColor(bg);
            if (old != null && pool != null) {
                pool.recycleBgDrawable(old);
            }
            rec.appliedBgMode = AndroidViewTypes.BG_MODE_SOLID;
            rec.appliedBgColor = bg;
            rec.appliedBgRadius = 0f;
            rec.appliedBorderW = 0;
            rec.appliedBorderColor = 0;
            rec.dirtyFlags |= AndroidViewTypes.DIRTY_BACKGROUND;
            applyRoundedClip(rec, pool);
            return;
        }
        final int bc = (bw > 0) ? (rec.hasBorderColor ? rec.borderColor : Color.BLACK) : Color.TRANSPARENT;
        GradientDrawable d = rec.bgDrawable;
        boolean newlyBound = (d == null);
        if (!newlyBound
                && rec.appliedBgMode == AndroidViewTypes.BG_MODE_GRADIENT
                && bg == rec.appliedBgColor
                && rad == rec.appliedBgRadius
                && bw == rec.appliedBorderW
                && bc == rec.appliedBorderColor) {
            applyRoundedClip(rec, pool);
            return;
        }
        if (newlyBound) {
            d = (pool != null) ? pool.obtainBgDrawable() : new GradientDrawable();
            rec.bgDrawable = d;
        }
        d.setColor(bg);
        d.setCornerRadius(rad);
        d.setStroke(bw, bc);
        rec.appliedBgMode = AndroidViewTypes.BG_MODE_GRADIENT;
        rec.appliedBgColor = bg;
        rec.appliedBgRadius = rad;
        rec.appliedBorderW = bw;
        rec.appliedBorderColor = bc;
        if (newlyBound) {
            rec.view.setBackground(d);
            rec.dirtyFlags |= AndroidViewTypes.DIRTY_BACKGROUND;
        } else {
            rec.view.invalidate();
        }
        applyRoundedClip(rec, pool);
    }

    static void applyEditTextValueSuppressed(EditText et, TextFieldState st, String target) {
        String current = et.getText().toString();
        if (target.equals(current)) {
            return;
        }
        int prevLen = current.length();
        int selStart = et.getSelectionStart();
        int selEnd = et.getSelectionEnd();
        boolean wasAtEnd = (selStart < 0 || selEnd < 0 || (selStart == prevLen && selEnd == prevLen));

        st.suppressCallback = true;
        try {
            et.clearComposingText();
            et.setText(target);
            int newLen = target.length();
            if (wasAtEnd) {
                et.setSelection(newLen);
            } else {
                int ns = Math.max(0, Math.min(selStart, newLen));
                int ne = Math.max(ns, Math.min(selEnd, newLen));
                et.setSelection(ns, ne);
            }
        } finally {
            st.suppressCallback = false;
        }
    }

    static void flushPendingTextPair(EditText et, TextFieldState st) {
        if (!st.hasPendingText || !st.hasPendingRev) {
            return;
        }
        long incomingRev = st.pendingRev;
        String incomingText = st.pendingText;
        st.hasPendingText = false;
        st.pendingText = null;
        st.hasPendingRev = false;

        if (incomingRev <= st.maxSeenRev) {
            return; /* Reject stale (<) or echo (==) programmatic write. */
        }
        st.maxSeenRev = incomingRev;
        st.committedText = incomingText;
        applyEditTextValueSuppressed(et, st, incomingText);
    }

    static void cancelAlphaAnimation(NodeRecord rec) {
        if (rec.alphaEndAction != null) {
            rec.alphaEndAction = null;
            rec.view.animate().cancel();
        }
    }

    static void cancelTransformAnimation(NodeRecord rec) {
        if (rec.transformAnimator != null) {
            rec.transformAnimator.cancel();
            rec.transformAnimator = null;
        }
        rec.hasAnimTarget = false;
    }

    /**
     * Launch a short tactile or alert scale-pop tracked in rec.transformAnimator so
     * cancelTransformAnimation() on app transform writes, retirement, reset, or pool
     * recycling always stops it cleanly without touching View.animate() (shared with opacity).
     */
    static void startFeedbackScale(final NodeRecord rec, final float fromScale, long durationMs) {
        if (rec == null || rec.view == null || !ValueAnimator.areAnimatorsEnabled()) {
            return;
        }
        cancelTransformAnimation(rec);
        final View targetView = rec.view;
        final long expectedInc = rec.incarnation;
        rec.dirtyFlags |= AndroidViewTypes.DIRTY_SCALE;
        targetView.setScaleX(fromScale);
        targetView.setScaleY(fromScale);
        final ValueAnimator va = ValueAnimator.ofFloat(fromScale, 1.0f);
        va.setDuration(durationMs);
        va.setInterpolator(new android.view.animation.DecelerateInterpolator(1.6f));
        va.addUpdateListener(new ValueAnimator.AnimatorUpdateListener() {
            @Override
            public void onAnimationUpdate(ValueAnimator animation) {
                if (rec.incarnation != expectedInc || rec.view != targetView
                        || rec.transformAnimator != va) {
                    return;
                }
                float s = (Float) animation.getAnimatedValue();
                targetView.setScaleX(s);
                targetView.setScaleY(s);
            }
        });
        va.addListener(new AnimatorListenerAdapter() {
            @Override
            public void onAnimationEnd(Animator animation) {
                if (rec.transformAnimator == va) {
                    rec.transformAnimator = null;
                    if (rec.incarnation == expectedInc && rec.view == targetView) {
                        rec.setDirty(AndroidViewTypes.DIRTY_SCALE, rec.scaleQ8 != 256);
                    }
                }
            }
            @Override
            public void onAnimationCancel(Animator animation) {
                if (rec.transformAnimator == va) {
                    rec.transformAnimator = null;
                }
            }
        });
        rec.transformAnimator = va;
        va.start();
    }

    static void applyTransformValues(NodeRecord rec, float tx, float ty, float rotation, float scale) {
        View v = rec.view;
        int dirty = rec.dirtyFlags;
        if ((tx != 0f || (dirty & AndroidViewTypes.DIRTY_TRANSLATE_X) != 0) && v.getTranslationX() != tx) {
            v.setTranslationX(tx);
        }
        if ((ty != 0f || (dirty & AndroidViewTypes.DIRTY_TRANSLATE_Y) != 0) && v.getTranslationY() != ty) {
            v.setTranslationY(ty);
        }
        if ((rotation != 0f || (dirty & AndroidViewTypes.DIRTY_ROTATION) != 0) && v.getRotation() != rotation) {
            v.setRotation(rotation);
        }
        if ((scale != 1f || (dirty & AndroidViewTypes.DIRTY_SCALE) != 0)
                && (v.getScaleX() != scale || v.getScaleY() != scale)) {
            v.setScaleX(scale);
            v.setScaleY(scale);
        }
        rec.setDirty(AndroidViewTypes.DIRTY_TRANSLATE_X, tx != 0f);
        rec.setDirty(AndroidViewTypes.DIRTY_TRANSLATE_Y, ty != 0f);
        rec.setDirty(AndroidViewTypes.DIRTY_ROTATION, rotation != 0f);
        rec.setDirty(AndroidViewTypes.DIRTY_SCALE, scale != 1f);
    }

    static void applyCompositorTransform(final NodeRecord rec, float density) {
        final View v = rec.view;
        final float targetTx = (rec.translateXQ4 / 16.0f) * density;
        final float targetTy = (rec.translateYQ4 / 16.0f) * density;
        final float targetRot = rec.rotateQ4 / 16.0f;
        final float targetScale = rec.scaleQ8 / 256.0f;
        /* Lazy-pivot materialization: when a non-identity rotate or scale activates
         * after setFrame already ran, center the explicit RenderNode pivot on demand. */
        if ((targetRot != 0f || targetScale != 1f)
                && (rec.dirtyFlags & AndroidViewTypes.DIRTY_PIVOT) == 0
                && rec.hasInitialFrame) {
            int wPx = Math.max(0, Math.round((rec.frameWQ4 / 16.0f) * density));
            int hPx = Math.max(0, Math.round((rec.frameHQ4 / 16.0f) * density));
            v.setPivotX(wPx * 0.5f);
            v.setPivotY(hPx * 0.5f);
            rec.dirtyFlags |= AndroidViewTypes.DIRTY_PIVOT;
        }
        /* Live 120 Hz pinch/pan/scroll zero-alloc fast path (animDurationMs <= 0). */
        if (!rec.hasInitialFrame || rec.animDurationMs <= 0) {
            if (rec.transformAnimator != null) {
                cancelTransformAnimation(rec);
            }
            applyTransformValues(rec, targetTx, targetTy, targetRot, targetScale);
            return;
        }
        /* Coalesce redundant prop updates targeting the same active animation endpoint, duration, and curve. */
        if (rec.transformAnimator != null && rec.hasAnimTarget
                && rec.animTargetTx == targetTx && rec.animTargetTy == targetTy
                && rec.animTargetRot == targetRot && rec.animTargetScale == targetScale
                && rec.animTargetDurationMs == rec.animDurationMs
                && rec.animTargetCurve == rec.animCurve) {
            return;
        }
        if (rec.transformAnimator == null
                && v.getTranslationX() == targetTx && v.getTranslationY() == targetTy
                && v.getRotation() == targetRot
                && v.getScaleX() == targetScale && v.getScaleY() == targetScale) {
            return;
        }
        cancelTransformAnimation(rec);
        if (!ValueAnimator.areAnimatorsEnabled()) {
            applyTransformValues(rec, targetTx, targetTy, targetRot, targetScale);
            return;
        }
        final float sTx = v.getTranslationX(), sTy = v.getTranslationY();
        final float sRot = v.getRotation(), sSc = v.getScaleX();
        final int curve = rec.animCurve;
        rec.hasAnimTarget = true;
        rec.animTargetTx = targetTx;
        rec.animTargetTy = targetTy;
        rec.animTargetRot = targetRot;
        rec.animTargetScale = targetScale;
        rec.animTargetDurationMs = rec.animDurationMs;
        rec.animTargetCurve = curve;
        ValueAnimator va = ValueAnimator.ofFloat(0f, 1f);
        va.setDuration(rec.animDurationMs);
        va.addUpdateListener(new ValueAnimator.AnimatorUpdateListener() {
            @Override
            public void onAnimationUpdate(ValueAnimator anim) {
                if (rec.transformAnimator != anim) return;
                float u = ((Float) anim.getAnimatedValue()).floatValue();
                float e = u;
                if (curve == AmProtocol.ANIM_CURVE_SPRING_SNAPPY || curve == AmProtocol.ANIM_CURVE_SPRING_BOUNCY) {
                    double zeta = (curve == AmProtocol.ANIM_CURVE_SPRING_BOUNCY) ? 0.62 : 0.86;
                    double wn = 2.0 * Math.PI;
                    double wd = wn * Math.sqrt(Math.max(0.01, 1.0 - zeta * zeta));
                    e = (float) (1.0 - Math.exp(-zeta * wn * u) *
                        (Math.cos(wd * u) + (zeta / Math.sqrt(Math.max(0.01, 1.0 - zeta * zeta))) * Math.sin(wd * u)));
                } else if (curve == AmProtocol.ANIM_CURVE_EASE_IN_OUT) {
                    e = u * u * (3f - 2f * u);
                }
                applyTransformValues(rec, sTx + (targetTx - sTx) * e,
                    sTy + (targetTy - sTy) * e, sRot + (targetRot - sRot) * e,
                    sSc + (targetScale - sSc) * e);
            }
        });
        va.addListener(new AnimatorListenerAdapter() {
            @Override
            public void onAnimationEnd(Animator animation) {
                if (rec.transformAnimator == animation) {
                    rec.transformAnimator = null;
                    rec.hasAnimTarget = false;
                }
            }
        });
        rec.transformAnimator = va;
        va.start();
    }

    static void applyWave3Accessibility(int profile, NodeRecord rec) {
        if (profile != AmProtocol.PROFILE_WAVE3_V1 || rec == null) return;
        final AlienAccessibility.Semantics sem = AlienAccessibility.resolve(
            rec.kind, rec.a11yLabel, rec.a11yRole, rec.a11yTraits, rec.enabled);
        View target = AndroidViewTypes.semanticView(rec);
        if (sem.hidden) {
            rec.view.setContentDescription(null);
            rec.view.setAccessibilityDelegate(null);
            if (rec.scrollView != null) {
                rec.scrollView.setContentDescription(null);
                rec.scrollView.setAccessibilityDelegate(null);
                rec.scrollView.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_NO_HIDE_DESCENDANTS);
            }
            /* Hide the entire host (scroll container, overlay spinner, and descendants) in one step. */
            rec.view.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_NO_HIDE_DESCENDANTS);
            rec.setDirty(AndroidViewTypes.DIRTY_DESCRIPTION | AndroidViewTypes.DIRTY_A11Y_DELEGATE, false);
            rec.dirtyFlags |= AndroidViewTypes.DIRTY_A11Y_IMPORTANCE;
            return;
        }
        if (rec.scrollView != null) {
            /* Keep the FrameLayout overlay host transparent so TalkBack binds label/role to AlienScrollView. */
            rec.view.setContentDescription(null);
            rec.view.setAccessibilityDelegate(null);
            rec.view.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_NO);
        }
        boolean stop = AlienAccessibility.isAccessibilityStop(
            rec.kind, sem, rec.hasBoundTap, rec.hasBoundToggle);
        target.setImportantForAccessibility(stop
            ? View.IMPORTANT_FOR_ACCESSIBILITY_YES
            : View.IMPORTANT_FOR_ACCESSIBILITY_NO);
        target.setContentDescription(sem.name);
        rec.setDirty(AndroidViewTypes.DIRTY_DESCRIPTION, sem.name != null);
        rec.dirtyFlags |= AndroidViewTypes.DIRTY_A11Y_IMPORTANCE | AndroidViewTypes.DIRTY_A11Y_DELEGATE;
        final String className = AlienAccessibility.androidClassNameFor(sem.role);
        target.setAccessibilityDelegate(new View.AccessibilityDelegate() {
            @Override
            public void onInitializeAccessibilityNodeInfo(View host, AccessibilityNodeInfo info) {
                super.onInitializeAccessibilityNodeInfo(host, info);
                if (sem.name != null) {
                    info.setContentDescription(sem.name);
                }
                if (className != null) {
                    info.setClassName(className);
                }
                info.setHeading(sem.heading);
                info.setSelected(sem.selected);
                info.setEnabled(sem.enabled);
            }
        });
    }

    static void cancelLongPress(Handler uiHandler, NodeRecord rec) {
        if (rec.pendingLongPressRunnable != null) {
            uiHandler.removeCallbacks(rec.pendingLongPressRunnable);
            rec.pendingLongPressRunnable = null;
        }
    }

    static void updateWave3GestureTouchListener(final long id, final NodeRecord rec, final GestureHost host) {
        final Handler uiHandler = host.uiHandler();
        cancelLongPress(uiHandler, rec);
        View touchTarget = AndroidViewTypes.semanticView(rec);
        boolean needTouch = (rec.longPressHandlerId != 0L
            || rec.swipeHandlerId != 0L
            || rec.refreshHandlerId != 0L);
        if (!needTouch) {
            if (rec.gestureListener != null) {
                rec.gestureListener = null;
                touchTarget.setOnTouchListener(null);
            }
            return;
        }
        final int[] activePointer = new int[]{-1};
        final long[] downTime = new long[]{0L};
        final long[] downXQ4 = new long[]{0L};
        final long[] downYQ4 = new long[]{0L};
        final boolean[] movedBeyondLp = new boolean[]{false};
        final boolean[] lpFired = new boolean[]{false};
        final boolean[] multiPointer = new boolean[]{false};

        rec.gestureListener = new View.OnTouchListener() {
            @Override
            public boolean onTouch(View v, MotionEvent ev) {
                // A listener retained across unbind/destroy must not observe a reused record.
                if (rec.gestureListener != this) return false;
                int action = ev.getActionMasked();
                if (action == MotionEvent.ACTION_DOWN) {
                    activePointer[0] = ev.getPointerId(0);
                    downTime[0] = ev.getEventTime();
                    downXQ4[0] = host.pxToQ4(Math.round(ev.getRawX()));
                    downYQ4[0] = host.pxToQ4(Math.round(ev.getRawY()));
                    movedBeyondLp[0] = false;
                    lpFired[0] = false;
                    multiPointer[0] = false;
                    if (rec.pendingLongPressRunnable != null) {
                        uiHandler.removeCallbacks(rec.pendingLongPressRunnable);
                        rec.pendingLongPressRunnable = null;
                    }
                    if (rec.longPressHandlerId != 0L && rec.enabled) {
                        final Runnable lpTask = new Runnable() {
                            @Override
                            public void run() {
                                if (rec.pendingLongPressRunnable != this) return;
                                rec.pendingLongPressRunnable = null;
                                AlienViewBackend.LongPressListener longPressListener = host.longPressListener();
                                if (!movedBeyondLp[0] && !multiPointer[0] && !lpFired[0]
                                        && activePointer[0] != -1
                                        && host.nodes().get(id) == rec
                                        && rec.longPressHandlerId != 0L
                                        && longPressListener != null) {
                                    lpFired[0] = true;
                                    longPressListener.onLongPress(id, rec.longPressHandlerId,
                                        rec.longPressViewEpoch);
                                }
                            }
                        };
                        rec.pendingLongPressRunnable = lpTask;
                        uiHandler.postDelayed(lpTask, AlienGestureClassifier.LONG_PRESS_MIN_MS);
                    }
                    return false;
                }
                if (action == MotionEvent.ACTION_POINTER_DOWN || action == MotionEvent.ACTION_CANCEL) {
                    multiPointer[0] = true;
                    activePointer[0] = -1;
                    if (rec.pendingLongPressRunnable != null) {
                        uiHandler.removeCallbacks(rec.pendingLongPressRunnable);
                        rec.pendingLongPressRunnable = null;
                    }
                    return false;
                }
                int pidx = ev.findPointerIndex(activePointer[0]);
                if (pidx < 0) return false;
                long curXQ4 = host.pxToQ4(Math.round(ev.getRawX()));
                long curYQ4 = host.pxToQ4(Math.round(ev.getRawY()));
                if (Math.max(Math.abs(curXQ4 - downXQ4[0]), Math.abs(curYQ4 - downYQ4[0]))
                        > AlienGestureClassifier.LONG_PRESS_MAX_MOVE_Q4) {
                    movedBeyondLp[0] = true;
                    if (rec.pendingLongPressRunnable != null) {
                        uiHandler.removeCallbacks(rec.pendingLongPressRunnable);
                        rec.pendingLongPressRunnable = null;
                    }
                }
                if (action == MotionEvent.ACTION_UP) {
                    if (rec.pendingLongPressRunnable != null) {
                        uiHandler.removeCallbacks(rec.pendingLongPressRunnable);
                        rec.pendingLongPressRunnable = null;
                    }
                    activePointer[0] = -1;
                    if (lpFired[0] || multiPointer[0]) {
                        return lpFired[0];
                    }
                    AlienGestureClassifier.Sample s0 = new AlienGestureClassifier.Sample(
                        0, downXQ4[0], downYQ4[0], downTime[0], false, false);
                    AlienGestureClassifier.Sample s1 = new AlienGestureClassifier.Sample(
                        0, curXQ4, curYQ4, ev.getEventTime(), true, false);
                    AlienGestureClassifier.Binding lpB = (rec.longPressHandlerId != 0L && !movedBeyondLp[0])
                        ? new AlienGestureClassifier.Binding(id, rec.longPressHandlerId,
                            rec.longPressViewEpoch, 0L, rec.enabled, true) : null;
                    AlienGestureClassifier.Binding swB = (rec.swipeHandlerId != 0L)
                        ? new AlienGestureClassifier.Binding(id, rec.swipeHandlerId,
                            rec.swipeViewEpoch, 0L, rec.enabled, true) : null;
                    AlienGestureClassifier.Binding rfB = (rec.refreshHandlerId != 0L)
                        ? new AlienGestureClassifier.Binding(id, rec.refreshHandlerId,
                            rec.refreshViewEpoch, 0L, rec.enabled, true) : null;
                    long logicalY = (rec.scrollView != null) ? rec.scrollView.committedLogicalScrollYQ4 : 0L;
                    AlienGestureClassifier.NativeScrollAxis axis = (rec.scrollView != null)
                        ? AlienGestureClassifier.NativeScrollAxis.VERTICAL
                        : AlienGestureClassifier.NativeScrollAxis.NONE;
                    AlienGestureClassifier.Result res = AlienGestureClassifier.classify(
                        new AlienGestureClassifier.Sample[]{s0, s1}, lpB, swB, rfB,
                        axis, logicalY, rec.refreshing);
                    AlienViewBackend.LongPressListener longPressListener = host.longPressListener();
                    if (res.kind == AlienGestureClassifier.Kind.LONG_PRESS && longPressListener != null) {
                        longPressListener.onLongPress(id, rec.longPressHandlerId, rec.longPressViewEpoch);
                        return true;
                    }
                    AlienViewBackend.RefreshListener refreshListener = host.refreshListener();
                    if (res.kind == AlienGestureClassifier.Kind.REFRESH && refreshListener != null) {
                        refreshListener.onRefresh(id, rec.refreshHandlerId, (int) res.arg0,
                            rec.refreshViewEpoch);
                        return true;
                    }
                    AlienViewBackend.SwipeListener swipeListener = host.swipeListener();
                    if (res.kind == AlienGestureClassifier.Kind.SWIPE && swipeListener != null) {
                        swipeListener.onSwipe(id, rec.swipeHandlerId, res.direction,
                            (int) res.arg0, (int) res.arg2, (int) res.elapsedMs, rec.swipeViewEpoch);
                        return true;
                    }
                }
                return false;
            }
        };
        touchTarget.setOnTouchListener(rec.gestureListener);
    }

    static void updateRefreshSpinner(Context context, NodeRecord rec, int spinnerSizePx) {
        if (rec == null || rec.scrollView == null || !(rec.view instanceof FrameLayout)) return;
        FrameLayout host = (FrameLayout) rec.view;
        if (rec.refreshing) {
            if (rec.refreshSpinner == null) {
                ProgressBar pb = new ProgressBar(context);
                pb.setIndeterminate(true);
                FrameLayout.LayoutParams lp = new FrameLayout.LayoutParams(spinnerSizePx, spinnerSizePx,
                    Gravity.TOP | Gravity.CENTER_HORIZONTAL);
                host.addView(pb, lp);
                rec.refreshSpinner = pb;
            }
            rec.refreshSpinner.setVisibility(View.VISIBLE);
        } else if (rec.refreshSpinner != null) {
            rec.refreshSpinner.setVisibility(View.GONE);
        }
    }
}
