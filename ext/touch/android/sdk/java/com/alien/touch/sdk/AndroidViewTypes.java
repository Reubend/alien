package com.alien.touch.sdk;

import android.animation.StateListAnimator;
import android.animation.ValueAnimator;
import android.content.Context;
import android.content.res.ColorStateList;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Outline;
import android.graphics.Typeface;
import android.graphics.drawable.Drawable;
import android.graphics.drawable.GradientDrawable;
import android.util.TypedValue;
import android.view.Gravity;
import android.view.View;
import android.view.ViewGroup;
import android.view.ViewOutlineProvider;
import android.widget.Button;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.widget.ProgressBar;
import android.widget.ScrollView;
import android.widget.TextView;

import com.alien.touch.AlienImageLruCache;
import com.alien.touch.AlienViewBackend;
import com.alien.touch.AmProtocol;

/**
 * Package-private state records, pooled views, dirty-flag masks, and pure helpers
 * shared across AndroidViewBackend and its presentation/chrome helpers.
 */
final class AndroidViewTypes {

    private AndroidViewTypes() {}

    static final int DIRTY_ALPHA = 1;
    static final int DIRTY_Z = 1 << 1;
    static final int DIRTY_TRANSLATE_X = 1 << 2;
    static final int DIRTY_TRANSLATE_Y = 1 << 3;
    static final int DIRTY_ROTATION = 1 << 4;
    static final int DIRTY_SCALE = 1 << 5;
    static final int DIRTY_PIVOT = 1 << 6;
    static final int DIRTY_BACKGROUND = 1 << 7;
    static final int DIRTY_OUTLINE = 1 << 8;
    static final int DIRTY_GROUP_CLIP = 1 << 9;
    static final int DIRTY_ENABLED = 1 << 10;
    static final int DIRTY_DESCRIPTION = 1 << 11;
    static final int DIRTY_A11Y_DELEGATE = 1 << 12;
    static final int DIRTY_A11Y_IMPORTANCE = 1 << 13;
    static final int DIRTY_TAP = 1 << 14;
    static final int DIRTY_TAG = 1 << 15;
    static final int DIRTY_IMAGE_TINT = 1 << 16;
    static final int DIRTY_IMAGE_DRAWABLE = 1 << 17;

    static final int BG_MODE_NONE = 0;
    static final int BG_MODE_SOLID = 1;
    static final int BG_MODE_GRADIENT = 2;

    interface ScrollHost {
        int pxToQ4(int px);
        AlienViewBackend.ScrollListener scrollListener();
    }

    /** ScrollView wrapper hosting a bounded rebased AlienLayoutViewGroup surface. */
    static final class AlienScrollView extends ScrollView {
        final ScrollHost host;
        final long nodeId;
        final boolean isLazyList;
        final AlienLayoutViewGroup surface;
        boolean suppressScrollCallback;
        long bindIncarnation;
        long scrollHandlerId;
        long scrollViewEpoch = 1L;
        long scrollGen;
        long lastJumpSeq;
        boolean hasJumpWatermark;
        boolean hasListWindow;
        boolean windowHadZeroHeight;
        long listId;
        long logicalBaseYQ4;
        long windowOriginYQ4;
        long contentHQ4;
        long committedLogicalScrollYQ4;
        long pendingLogicalScrollYQ4;
        boolean hasPendingScroll;
        int viewportHQ4;
        int viewportWPx;
        int lastSurfaceHPx;
        int lastScrollY;
        long lastScrollTimeNs;
        boolean hasLastScrollTime;
        int pendingPhysicalScrollYPx;
        boolean hasPendingPhysicalScroll;

        AlienScrollView(Context ctx, ScrollHost host, long nodeId, boolean isLazyList, long bindIncarnation) {
            super(ctx);
            this.host = host;
            this.nodeId = nodeId;
            this.isLazyList = isLazyList;
            this.bindIncarnation = bindIncarnation;
            this.surface = new AlienLayoutViewGroup(ctx);
            this.surface.setClipChildren(true);
            this.surface.setClipToPadding(true);
            setClipChildren(true);
            setClipToPadding(true);
            setOutlineProvider(ViewOutlineProvider.BOUNDS);
            setClipToOutline(true);
            setFillViewport(false);
            setVerticalScrollBarEnabled(true);
            addView(surface, new FrameLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));
        }

        @Override
        protected void dispatchDraw(Canvas canvas) {
            int save = canvas.save();
            try {
                int sx = getScrollX();
                int sy = getScrollY();
                int left = sx + getPaddingLeft();
                int top = sy + getPaddingTop();
                int right = Math.max(left, sx + getWidth() - getPaddingRight());
                int bottom = Math.max(top, sy + getHeight() - getPaddingBottom());
                canvas.clipRect(left, top, right, bottom);
                super.dispatchDraw(canvas);
            } finally {
                canvas.restoreToCount(save);
            }
        }

        /**
         * Deterministically abort any active OverScroller fling across Android API 29-35.
         * Calling smoothScrollBy(0, 0) twice guarantees the second call hits
         * duration <= ANIMATED_SCROLL_GAP and executes mScroller.abortAnimation().
         */
        private void abortActiveFlingLocked() {
            if (getChildCount() > 0) {
                smoothScrollBy(0, 0);
                smoothScrollBy(0, 0);
            }
        }

        private void applyPhysicalScrollLocked(int physYPx) {
            int clamped = Math.max(0, physYPx);
            int surfH = surface.getHeight();
            int vpH = getHeight();
            if (surfH > 0 && vpH > 0) {
                int maxPhysY = Math.max(0, surfH - vpH);
                if (clamped <= maxPhysY) {
                    hasPendingPhysicalScroll = false;
                    scrollTo(0, clamped);
                    lastScrollY = getScrollY();
                    return;
                }
            }
            /* Surface not yet laid out (or expanding on next layout pass): defer until onLayout. */
            pendingPhysicalScrollYPx = clamped;
            hasPendingPhysicalScroll = true;
            if (surfH > 0) {
                scrollTo(0, clamped);
                lastScrollY = getScrollY();
            }
        }

        /** Cancel active OverScroller fling and position scroll offset (caller holds suppress flag). */
        void cancelFlingAndScrollToPhysicalLocked(int physYPx) {
            abortActiveFlingLocked();
            applyPhysicalScrollLocked(physYPx);
        }

        void scrollToPhysicalSuppressed(int physYPx) {
            suppressScrollCallback = true;
            hasLastScrollTime = false;
            try {
                cancelFlingAndScrollToPhysicalLocked(physYPx);
            } finally {
                suppressScrollCallback = false;
            }
        }

        void syncPhysicalSuppressed(int physYPx) {
            suppressScrollCallback = true;
            try {
                applyPhysicalScrollLocked(physYPx);
            } finally {
                suppressScrollCallback = false;
            }
        }

        void cancelFlingForDestroy() {
            suppressScrollCallback = true;
            hasPendingPhysicalScroll = false;
            hasLastScrollTime = false;
            abortActiveFlingLocked();
        }

        @Override
        protected void onLayout(boolean changed, int l, int t, int r, int b) {
            /* Android may clamp scrollY while laying out a new window (e.g. rotation).
             * That clamp is not a user drag and must not replace core's logical offset. */
            boolean prevSuppress = suppressScrollCallback;
            suppressScrollCallback = true;
            try {
                super.onLayout(changed, l, t, r, b);
                if (hasPendingPhysicalScroll && surface.getHeight() > 0) {
                    int vpH = Math.max(0, b - t);
                    int maxPhysY = Math.max(0, surface.getHeight() - vpH);
                    int target = Math.min(pendingPhysicalScrollYPx, maxPhysY);
                    if (pendingPhysicalScrollYPx <= maxPhysY || surface.getHeight() >= lastSurfaceHPx) {
                        hasPendingPhysicalScroll = false;
                    }
                    super.scrollTo(0, target);
                }
                lastScrollY = getScrollY();
            } finally {
                suppressScrollCallback = prevSuppress;
            }
        }

        /** Quantize scroll speed into coarse overscan buckets (am_layout.c adds |vel|/256 rows):
         *  0 rows below 1800 px/s (keeps 120 Hz intra-window fast path active),
         *  +1 row at 1800..3600 px/s, +2 rows at >= 3600 px/s.
         *  Uses unsigned 64-bit quotient/remainder math so every long (signedDyPx, dtMs) pair
         *  is exact with zero overflow (including Long.MIN_VALUE and Long.MAX_VALUE). */
        static int quantizeScrollVelocityQ4(long signedDyPx, long dtMs) {
            if (signedDyPx == 0L || dtMs <= 0L) return 0;
            long uDy = (signedDyPx < 0L) ? -signedDyPx : signedDyPx;
            long q = Long.divideUnsigned(uDy, dtMs);
            long r = Long.remainderUnsigned(uDy, dtMs);
            int mag;
            if (Long.compareUnsigned(q, 4L) >= 0) {
                mag = 512;
            } else if (q == 3L) {
                long need36 = (dtMs / 5L) * 3L + ((dtMs % 5L) * 3L + 4L) / 5L;
                mag = (r >= need36) ? 512 : 256;
            } else if (q == 2L) {
                mag = 256;
            } else if (q == 1L) {
                long need18 = (dtMs / 5L) * 4L + ((dtMs % 5L) * 4L + 4L) / 5L;
                mag = (r >= need18) ? 256 : 0;
            } else {
                mag = 0;
            }
            return (signedDyPx < 0L) ? -mag : mag;
        }

        @Override
        protected void onScrollChanged(int l, int t, int oldl, int oldt) {
            super.onScrollChanged(l, t, oldl, oldt);
            AlienViewBackend.ScrollListener scrollListener = host.scrollListener();
            if (suppressScrollCallback || scrollListener == null) {
                lastScrollY = t;
                return;
            }
            hasPendingPhysicalScroll = false;
            long nowNs = System.nanoTime();
            int velocityQ4 = 0;
            if (hasLastScrollTime) {
                long dtNs = nowNs - lastScrollTimeNs;
                if (dtNs > 0L) {
                    long dtMs = Math.max(1L, dtNs / 1_000_000L);
                    velocityQ4 = quantizeScrollVelocityQ4((long) t - (long) lastScrollY, dtMs);
                }
            }
            lastScrollY = t;
            lastScrollTimeNs = nowNs;
            hasLastScrollTime = true;

            long logicalYQ4 = logicalBaseYQ4 + host.pxToQ4(t);
            if (logicalYQ4 < 0L) logicalYQ4 = 0L;
            pendingLogicalScrollYQ4 = logicalYQ4;
            hasPendingScroll = true;
            int vpH = (viewportHQ4 > 0) ? viewportHQ4 : host.pxToQ4(getHeight());
            scrollListener.onScroll(
                nodeId, scrollHandlerId, logicalYQ4, vpH, velocityQ4,
                scrollViewEpoch, scrollGen, bindIncarnation);
        }
    }

    static final class TextFieldState {
        long maxSeenRev;
        boolean hasPendingRev;
        long pendingRev;
        boolean hasPendingText;
        String pendingText;
        String committedText = "";
        boolean suppressCallback;
        boolean desiredFocused;
        boolean propEnabled = true;
        long changeHandlerId;
        long submitHandlerId;
        long viewEpoch = 1L;
        long submitViewEpoch = 1L;
    }

    static final class ToggleState {
        boolean committedChecked;
        boolean suppressCallback;
        long handlerId;
        long viewEpoch = 1L;
    }

    /** Unified per-node state. Add every new field's fresh-node default to reset(). */
    static final class NodeRecord {
        View view;
        int kind;
        long incarnation;
        boolean hasAppZIndex;
        int appZIndex;
        int dirtyFlags;
        AlienScrollView scrollView;
        TextFieldState textField;
        ToggleState toggle;
        GradientDrawable bgDrawable;
        boolean hasBgColor;
        int bgColor;
        boolean hasBorderColor;
        int borderColor;
        boolean hasBorderWidth;
        int borderWidthPx;
        boolean hasRadius;
        float radiusPx;
        boolean appHasBgColor;
        int appBgColor;
        boolean appHasBorderColor;
        int appBorderColor;
        boolean appHasBorderWidth;
        int appBorderWidthPx;
        boolean appHasRadius;
        float appRadiusPx;
        long dismissHandlerId;
        long dismissViewEpoch;
        boolean hasSyntheticChild;
        int scaleQ8;
        int translateXQ4;
        int translateYQ4;
        int rotateQ4;
        int animDurationMs;
        int animCurve;
        ValueAnimator transformAnimator;
        boolean hasAnimTarget;
        float animTargetTx;
        float animTargetTy;
        float animTargetRot;
        float animTargetScale;
        int animTargetDurationMs;
        int animTargetCurve;
        Runnable alphaEndAction;
        int sheetDetent;
        boolean hasInitialFrame;
        float frameDensity;
        String nativeKind;
        String nativeConfig;
        View nativeHostedView;
        boolean nativeMounted;
        long mountGen;
        long bindGen;

        /* Wave 3 IMAGE, gesture, refresh, nav transition, and TalkBack state */
        String assetId;
        String imageUri;
        String imagePlaceholder;
        int imageFit;
        int imageAspectQ4;
        int frameWQ4;
        int frameHQ4;
        volatile long imageRequestGen;
        int loadedAssetBucketPx;
        int pendingAssetBucketPx;
        boolean hasBundledAsset;
        String loadedAssetId;
        AlienImageLruCache.Key committedImageKey;
        AlienImageLruCache.Key pendingImageKey;
        boolean imageDirty;
        boolean imagePinned;
        long longPressHandlerId;
        long longPressViewEpoch;
        Runnable pendingLongPressRunnable;
        View.OnTouchListener gestureListener;
        long swipeHandlerId;
        long swipeViewEpoch;
        long refreshHandlerId;
        long refreshViewEpoch;
        boolean refreshing;
        ProgressBar refreshSpinner;
        int navTransition;
        boolean hasNavTransition;
        String a11yLabel;
        String a11yRole;
        int a11yTraits;
        boolean enabled;
        boolean hasBoundTap;
        boolean hasBoundToggle;
        String chromeRole;
        boolean isIcon;
        boolean hasFgColor;
        int fgColorArgb;
        boolean hasImageFit;
        float appliedClipRadius;
        int appliedBgMode;
        int appliedBgColor;
        float appliedBgRadius;
        int appliedBorderW;
        int appliedBorderColor;
        boolean bgDirty;

        NodeRecord(View view, int kind) {
            reset(view, kind);
        }

        void setDirty(int flag, boolean nonDefault) {
            dirtyFlags = nonDefault ? (dirtyFlags | flag) : (dirtyFlags & ~flag);
        }

        void reset(View nextView, int nextKind) {
            view = nextView;
            kind = nextKind;
            incarnation = 0L;
            hasAppZIndex = false;
            appZIndex = 0;
            dirtyFlags = 0;
            scrollView = null;
            textField = null;
            toggle = null;
            bgDrawable = null;
            hasBgColor = false;
            bgColor = 0;
            hasBorderColor = false;
            borderColor = 0;
            hasBorderWidth = false;
            borderWidthPx = 0;
            hasRadius = false;
            radiusPx = 0f;
            appHasBgColor = false;
            appBgColor = 0;
            appHasBorderColor = false;
            appBorderColor = 0;
            appHasBorderWidth = false;
            appBorderWidthPx = 0;
            appHasRadius = false;
            appRadiusPx = 0f;
            dismissHandlerId = 0L;
            dismissViewEpoch = 1L;
            hasSyntheticChild = false;
            scaleQ8 = 256;
            translateXQ4 = 0;
            translateYQ4 = 0;
            rotateQ4 = 0;
            animDurationMs = 0;
            animCurve = 0;
            transformAnimator = null;
            hasAnimTarget = false;
            animTargetTx = 0f;
            animTargetTy = 0f;
            animTargetRot = 0f;
            animTargetScale = 1f;
            animTargetDurationMs = 0;
            animTargetCurve = 0;
            alphaEndAction = null;
            sheetDetent = 0;
            hasInitialFrame = false;
            frameDensity = 0f;
            nativeKind = null;
            nativeConfig = "";
            nativeHostedView = null;
            nativeMounted = false;
            mountGen = 0L;
            bindGen = 0L;
            assetId = "";
            imageUri = "";
            imagePlaceholder = "";
            imageFit = AmProtocol.IMAGE_FIT_CONTAIN;
            imageAspectQ4 = 0;
            frameWQ4 = 0;
            frameHQ4 = 0;
            imageRequestGen = 0L;
            loadedAssetBucketPx = 0;
            pendingAssetBucketPx = 0;
            hasBundledAsset = false;
            loadedAssetId = "";
            committedImageKey = null;
            pendingImageKey = null;
            imageDirty = false;
            imagePinned = false;
            longPressHandlerId = 0L;
            longPressViewEpoch = 1L;
            pendingLongPressRunnable = null;
            gestureListener = null;
            swipeHandlerId = 0L;
            swipeViewEpoch = 1L;
            refreshHandlerId = 0L;
            refreshViewEpoch = 1L;
            refreshing = false;
            refreshSpinner = null;
            navTransition = AmProtocol.NAV_TRANSITION_NONE;
            hasNavTransition = false;
            a11yLabel = "";
            a11yRole = "";
            a11yTraits = 0;
            enabled = true;
            hasBoundTap = false;
            hasBoundToggle = false;
            chromeRole = null;
            isIcon = false;
            hasFgColor = false;
            fgColorArgb = 0;
            hasImageFit = false;
            appliedClipRadius = -1f;
            appliedBgMode = BG_MODE_NONE;
            appliedBgColor = 0;
            appliedBgRadius = -1f;
            appliedBorderW = -1;
            appliedBorderColor = 0;
            bgDirty = false;
        }
    }

    static final class RoundRectOutlineProvider extends ViewOutlineProvider {
        float radius;
        RoundRectOutlineProvider(float radius) { this.radius = radius; }
        @Override
        public void getOutline(View view, Outline outline) {
            outline.setRoundRect(0, 0, view.getWidth(), view.getHeight(), radius);
        }
    }

    static final class DirtyImageCommit {
        final long nodeId;
        final NodeRecord rec;
        final AlienImageLruCache.Key oldKey;
        final AlienImageLruCache.Key newKey;
        final boolean wasPinned;
        boolean hitCache;

        DirtyImageCommit(long nodeId, NodeRecord rec, AlienImageLruCache.Key oldKey,
                         AlienImageLruCache.Key newKey, boolean wasPinned) {
            this.nodeId = nodeId;
            this.rec = rec;
            this.oldKey = oldKey;
            this.newKey = newKey;
            this.wasPinned = wasPinned;
        }
    }

    /** Tracks the actual style, including chrome tint and the scale used to apply text size. */
    static final class PooledTextView extends TextView {
        private final Typeface defaultTypeface;
        private final int defaultGravity;
        private final int defaultMaxLines;
        private final int defaultMaxHeight;
        private int fontSizeQ4;
        private float appliedScaledDensity;
        private int fgColorArgb = Color.BLACK;
        private int maxLines;
        private int gravity;
        // -1 means the theme face, when it differs from the protocol's normal/bold faces.
        private int fontStyle;
        private final int defaultFontStyle;

        PooledTextView(Context context) {
            super(context);
            setTextColor(Color.BLACK);
            setIncludeFontPadding(true);
            defaultTypeface = getTypeface();
            defaultFontStyle = defaultTypeface == null
                ? Typeface.NORMAL : (defaultTypeface == Typeface.DEFAULT_BOLD ? Typeface.BOLD : -1);
            fontStyle = defaultFontStyle;
            gravity = defaultGravity = getGravity();
            maxLines = defaultMaxLines = getMaxLines();
            defaultMaxHeight = getMaxHeight();
        }

        void applyText(String next) {
            CharSequence cur = getText();
            if (cur != null && !(cur instanceof android.text.Spanned)
                    && cur.length() == next.length() && next.contentEquals(cur)) {
                return;
            }
            setText(next);
        }

        void applySize(int sizeQ4, float scaledDensity) {
            if (fontSizeQ4 == sizeQ4 && appliedScaledDensity == scaledDensity) return;
            setTextSize(TypedValue.COMPLEX_UNIT_PX, fontQ4ToPx(sizeQ4, scaledDensity));
            fontSizeQ4 = sizeQ4;
            appliedScaledDensity = scaledDensity;
        }

        void applyColor(int argb) {
            if (fgColorArgb == argb) return;
            setTextColor(argb);
            fgColorArgb = argb;
        }

        void applyWeight(int style) {
            if (fontStyle == style) return;
            setTypeface(null, style);
            fontStyle = style;
        }

        void applyMaxLines(int lines) {
            if (maxLines == lines) return;
            setMaxLines(lines);
            maxLines = lines;
        }

        void applyGravity(int nextGravity) {
            if (gravity == nextGravity) return;
            setGravity(nextGravity);
            gravity = nextGravity;
        }

        void resetText() {
            if (length() != 0) setText("");
            applyColor(Color.BLACK);
            if (fontStyle != defaultFontStyle) {
                // Clear TextView's synthetic style before restoring the original theme face.
                setTypeface(null, Typeface.NORMAL);
                if (defaultTypeface != null) setTypeface(defaultTypeface);
                fontStyle = defaultFontStyle;
            }
            if (maxLines != defaultMaxLines) {
                if (defaultMaxLines < 0) setMaxHeight(defaultMaxHeight);
                else setMaxLines(defaultMaxLines);
                maxLines = defaultMaxLines;
            }
            applyGravity(defaultGravity);
            // Size is restored on obtain, when the current configuration is known.
        }
    }

    /** Buttons keep their original theme defaults while deduplicating hot prop writes. */
    static final class PooledButton extends Button {
        final Drawable defaultBackground;
        final ColorStateList defaultColors;
        final Typeface defaultTypeface;
        final int defaultFontStyle;
        final int defaultMaxLines;
        final int defaultMaxHeight;
        final boolean defaultClickable;
        final float defaultElevation;
        final float defaultTranslationZ;
        private int fontSizeQ4;
        private float appliedScaledDensity;
        private boolean hasExplicitColor;
        private int fgColorArgb;
        private int fontStyle;
        private int maxLines;
        private int gravity;
        private boolean fontStyleDirty;

        PooledButton(Context context) {
            super(context);
            /* Disable theme StateListAnimator once at construction to avoid per-touch/recycle animator churn. */
            setStateListAnimator(null);
            setAllCaps(false);
            setPadding(0, 0, 0, 0);
            setMinWidth(0);
            setMinHeight(0);
            setMinimumWidth(0);
            setMinimumHeight(0);
            setGravity(Gravity.CENTER);
            setIncludeFontPadding(true);
            defaultBackground = getBackground();
            defaultColors = getTextColors();
            defaultTypeface = getTypeface();
            defaultFontStyle = defaultTypeface == null
                ? Typeface.NORMAL : (defaultTypeface == Typeface.DEFAULT_BOLD ? Typeface.BOLD : -1);
            fontStyle = defaultFontStyle;
            defaultMaxLines = maxLines = getMaxLines();
            defaultMaxHeight = getMaxHeight();
            gravity = Gravity.CENTER;
            defaultClickable = isClickable();
            defaultElevation = getElevation();
            defaultTranslationZ = getTranslationZ();
        }

        void applyText(String next) {
            CharSequence cur = getText();
            if (cur != null && !(cur instanceof android.text.Spanned)
                    && cur.length() == next.length() && next.contentEquals(cur)) {
                return;
            }
            setText(next);
        }

        void applySize(int sizeQ4, float scaledDensity) {
            if (fontSizeQ4 == sizeQ4 && appliedScaledDensity == scaledDensity) return;
            setTextSize(TypedValue.COMPLEX_UNIT_PX, fontQ4ToPx(sizeQ4, scaledDensity));
            fontSizeQ4 = sizeQ4;
            appliedScaledDensity = scaledDensity;
        }

        void applyColor(int argb) {
            if (hasExplicitColor && fgColorArgb == argb) return;
            setTextColor(argb);
            hasExplicitColor = true;
            fgColorArgb = argb;
        }

        void applyWeight(int style) {
            if (fontStyle == style) return;
            setTypeface(null, style);
            fontStyle = style;
            fontStyleDirty = (style != defaultFontStyle);
        }

        void applyMaxLines(int lines) {
            if (maxLines == lines) return;
            setMaxLines(lines);
            maxLines = lines;
        }

        void applyGravity(int nextGravity) {
            if (gravity == nextGravity) return;
            setGravity(nextGravity);
            gravity = nextGravity;
        }

        void resetDefaultColor() {
            if (hasExplicitColor || getTextColors() != defaultColors) {
                setTextColor(defaultColors);
                hasExplicitColor = false;
            }
        }

        void resetText() {
            if (length() != 0) setText("");
            if (hasExplicitColor || getTextColors() != defaultColors) {
                setTextColor(defaultColors);
                hasExplicitColor = false;
            }
            if (fontStyleDirty || fontStyle != defaultFontStyle || getTypeface() != defaultTypeface) {
                // Clear TextView's synthetic bold/italic paint flags before restoring theme face.
                setTypeface(null, Typeface.NORMAL);
                if (defaultTypeface != null) setTypeface(defaultTypeface);
                fontStyle = defaultFontStyle;
                fontStyleDirty = false;
            }
            if (maxLines != defaultMaxLines) {
                if (defaultMaxLines < 0) setMaxHeight(defaultMaxHeight);
                else setMaxLines(defaultMaxLines);
                maxLines = defaultMaxLines;
            }
            applyGravity(Gravity.CENTER);
        }
    }

    static float fontQ4ToPx(int fontSizeQ4, float scaledDensity) {
        return (fontSizeQ4 / 16.0f) * scaledDensity;
    }

    static int rgbaToArgb(int rgba) {
        return ((rgba & 0xFF) << 24) | ((rgba >>> 8) & 0x00FFFFFF);
    }

    static boolean argbIsDark(int argb) {
        double r = Color.red(argb) / 255.0;
        double g = Color.green(argb) / 255.0;
        double b = Color.blue(argb) / 255.0;
        return (0.299 * r + 0.587 * g + 0.114 * b) < 0.28;
    }

    static boolean chromeOwnsBackground(String role) {
        return "chrome:nav".equals(role)
            || "chrome:tabbar".equals(role)
            || "chrome:tab_active".equals(role)
            || "chrome:glass_pill".equals(role)
            || "chrome:chip".equals(role)
            || "chrome:chip_active".equals(role)
            || "chrome:action_btn".equals(role)
            || "chrome:fab".equals(role)
            || "chrome:card".equals(role);
    }

    /** Single-line LTR fast-measure gate (ASCII + precomposed Latin-1/Ext-A/B + General Punctuation). */
    static boolean isSimplePrintableAscii(String s) {
        return TextMeasureCache.isSimpleSingleLineLtr(s);
    }

    /** Return the primary interactive/scrollable View for accessibility, test-id, and tap binding. */
    static View semanticView(NodeRecord rec) {
        return (rec.scrollView != null) ? rec.scrollView : rec.view;
    }

    /** Reset only backend-owned mutations; the view is already detached and its callbacks retired. */
    static void resetPooledView(NodeRecord rec, ViewPool pool) {
        View v = rec.view;
        int flags = rec.dirtyFlags;
        PooledButton b = (v instanceof PooledButton) ? (PooledButton) v : null;
        if ((flags & DIRTY_TAP) != 0) v.setClickable(b != null && b.defaultClickable);
        GradientDrawable oldBg = rec.bgDrawable;
        rec.bgDrawable = null;
        if ((flags & DIRTY_BACKGROUND) != 0) {
            v.setBackground(b != null ? b.defaultBackground : null);
            if (b != null) b.setPadding(0, 0, 0, 0);
        } else if (oldBg != null) {
            v.setBackground(b != null ? b.defaultBackground : null);
        }
        if (oldBg != null && pool != null) {
            pool.recycleBgDrawable(oldBg);
        }
        if ((flags & DIRTY_OUTLINE) != 0) {
            ViewOutlineProvider oldOutline = v.getOutlineProvider();
            v.setOutlineProvider(ViewOutlineProvider.BACKGROUND);
            v.setClipToOutline(false);
            if (pool != null && oldOutline instanceof RoundRectOutlineProvider) {
                pool.recycleOutlineProvider((RoundRectOutlineProvider) oldOutline);
            }
        }
        if ((flags & DIRTY_GROUP_CLIP) != 0) {
            ((ViewGroup) v).setClipChildren(false);
            ((ViewGroup) v).setClipToPadding(false);
        }
        if (v.isPressed()) v.setPressed(false);
        if ((flags & DIRTY_ENABLED) != 0) v.setEnabled(true);
        if ((flags & DIRTY_ALPHA) != 0) v.setAlpha(1f);
        if (b != null) {
            resetButtonZ(b, flags);
        } else if ((flags & DIRTY_Z) != 0) {
            v.setElevation(0f);
            v.setTranslationZ(0f);
        }
        if ((flags & DIRTY_TRANSLATE_X) != 0) v.setTranslationX(0f);
        if ((flags & DIRTY_TRANSLATE_Y) != 0) v.setTranslationY(0f);
        if ((flags & DIRTY_ROTATION) != 0) v.setRotation(0f);
        if ((flags & DIRTY_SCALE) != 0) {
            v.setScaleX(1f);
            v.setScaleY(1f);
        }
        if ((flags & DIRTY_PIVOT) != 0) v.resetPivot();
        if ((flags & DIRTY_DESCRIPTION) != 0) v.setContentDescription(null);
        if ((flags & DIRTY_A11Y_IMPORTANCE) != 0) {
            v.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_AUTO);
        }
        if ((flags & DIRTY_TAG) != 0) v.setTag(null);
    }

    static void resetButtonZ(PooledButton b, int flags) {
        StateListAnimator animator = b.getStateListAnimator();
        // The button theme can change Z on press, even without a protocol setter.
        if ((flags & DIRTY_Z) == 0 && (animator == null
                || (b.getElevation() == b.defaultElevation && b.getTranslationZ() == b.defaultTranslationZ))) {
            return;
        }
        if (animator != null) b.setStateListAnimator(null);
        b.setElevation(b.defaultElevation);
        b.setTranslationZ(b.defaultTranslationZ);
        // Forget the last matched state so the theme can reapply its Z on attach.
        if (animator != null) b.setStateListAnimator(animator);
    }

    static void retireScrollView(AlienScrollView sv) {
        sv.setContentDescription(null);
        sv.setTag(null);
        if (sv.hasFocus()) sv.clearFocus();
        sv.cancelFlingForDestroy();
    }

    static void setNodeImageBitmap(NodeRecord rec, Bitmap bitmap) {
        ((ImageView) rec.view).setImageBitmap(bitmap);
        rec.dirtyFlags |= DIRTY_IMAGE_DRAWABLE;
    }

    static void setNodeImageResource(NodeRecord rec, int resId) {
        ((ImageView) rec.view).setImageResource(resId);
        rec.dirtyFlags |= DIRTY_IMAGE_DRAWABLE;
    }

    static void clearNodeImage(NodeRecord rec) {
        if ((rec.dirtyFlags & DIRTY_IMAGE_DRAWABLE) != 0) {
            ((ImageView) rec.view).setImageDrawable(null);
            rec.dirtyFlags &= ~DIRTY_IMAGE_DRAWABLE;
        }
    }

    static void setNodeImageTint(NodeRecord rec, ColorStateList tint) {
        if (tint != null || (rec.dirtyFlags & DIRTY_IMAGE_TINT) != 0) {
            ((ImageView) rec.view).setImageTintList(tint);
            rec.setDirty(DIRTY_IMAGE_TINT, tint != null);
        }
    }

    /** Cached M3 active-chrome tint lists (avoids per-commit PorterDuffColorFilter allocation). */
    static final ColorStateList M3_TINT_DARK = ColorStateList.valueOf(0xFFE8DEF8);
    static final ColorStateList M3_TINT_LIGHT = ColorStateList.valueOf(0xFF1D192B);

    static boolean isTintedChromeRole(String role) {
        return "chrome:chip_active".equals(role)
            || "chrome:tab_active".equals(role)
            || "chrome:action_btn".equals(role);
    }

    /** Bounded per-backend pools for recycled Android views, drawables, outlines, and NodeRecords. */
    static final class ViewPool {
        private static final int MAX_VIEW_POOL = 96;
        private static final int MAX_BG_DRAWABLE_POOL = 128;
        private final NodeRecord[] recordPool = new NodeRecord[256];
        private int recordPoolCount;
        private final PooledTextView[] textViewPool = new PooledTextView[MAX_VIEW_POOL];
        private int textViewPoolCount;
        private final AlienLayoutViewGroup[] boxPool = new AlienLayoutViewGroup[MAX_VIEW_POOL];
        private int boxPoolCount;
        private final ImageView[] imagePool = new ImageView[MAX_VIEW_POOL];
        private int imagePoolCount;
        private final PooledButton[] buttonPool = new PooledButton[MAX_VIEW_POOL];
        private int buttonPoolCount;
        private final View[] spacerPool = new View[32];
        private int spacerPoolCount;
        private long nextIncarnation;
        private final GradientDrawable[] bgDrawablePool = new GradientDrawable[MAX_BG_DRAWABLE_POOL];
        private int bgDrawablePoolCount;
        private final RoundRectOutlineProvider[] outlinePool = new RoundRectOutlineProvider[MAX_VIEW_POOL];
        private int outlinePoolCount;

        GradientDrawable obtainBgDrawable() {
            if (bgDrawablePoolCount > 0) {
                GradientDrawable d = bgDrawablePool[--bgDrawablePoolCount];
                bgDrawablePool[bgDrawablePoolCount] = null;
                return d;
            }
            return new GradientDrawable();
        }

        void recycleBgDrawable(GradientDrawable d) {
            if (d == null || bgDrawablePoolCount >= bgDrawablePool.length) return;
            d.setCallback(null);
            d.setTintList(null);
            d.setColorFilter(null);
            d.setAlpha(255);
            bgDrawablePool[bgDrawablePoolCount++] = d;
        }

        RoundRectOutlineProvider obtainOutlineProvider(float radius) {
            if (outlinePoolCount > 0) {
                RoundRectOutlineProvider p = outlinePool[--outlinePoolCount];
                outlinePool[outlinePoolCount] = null;
                p.radius = radius;
                return p;
            }
            return new RoundRectOutlineProvider(radius);
        }

        void recycleOutlineProvider(RoundRectOutlineProvider p) {
            if (p == null || outlinePoolCount >= outlinePool.length) return;
            p.radius = 0f;
            outlinePool[outlinePoolCount++] = p;
        }

        /** Detach and recycle GradientDrawable/RoundRectOutlineProvider for views not returned to a view pool. */
        void releaseUnpooledDecorations(NodeRecord rec) {
            View v = rec.view;
            if (v == null) return;
            GradientDrawable oldBg = rec.bgDrawable;
            if (oldBg != null) {
                rec.bgDrawable = null;
                v.setBackground(null);
                recycleBgDrawable(oldBg);
            }
            if ((rec.dirtyFlags & DIRTY_OUTLINE) != 0) {
                ViewOutlineProvider oldOutline = v.getOutlineProvider();
                v.setOutlineProvider(ViewOutlineProvider.BACKGROUND);
                v.setClipToOutline(false);
                if (oldOutline instanceof RoundRectOutlineProvider) {
                    recycleOutlineProvider((RoundRectOutlineProvider) oldOutline);
                }
            }
        }

        PooledTextView obtainTextView(Context context, int defaultFontSizeQ4, float scaledDensity) {
            PooledTextView tv;
            if (textViewPoolCount > 0) {
                tv = textViewPool[--textViewPoolCount];
                textViewPool[textViewPoolCount] = null;
            } else {
                tv = new PooledTextView(context);
            }
            tv.applySize(defaultFontSizeQ4, scaledDensity);
            return tv;
        }

        boolean recycleTextView(NodeRecord rec) {
            if (textViewPoolCount >= textViewPool.length) return false;
            PooledTextView tv = (PooledTextView) rec.view;
            resetPooledView(rec, this);
            tv.resetText();
            textViewPool[textViewPoolCount++] = tv;
            return true;
        }

        AlienLayoutViewGroup obtainLayoutGroup(Context context) {
            if (boxPoolCount > 0) {
                AlienLayoutViewGroup vg = boxPool[--boxPoolCount];
                boxPool[boxPoolCount] = null;
                return vg;
            }
            return new AlienLayoutViewGroup(context);
        }

        boolean recycleLayoutGroup(NodeRecord rec) {
            AlienLayoutViewGroup vg = (AlienLayoutViewGroup) rec.view;
            if (boxPoolCount >= boxPool.length || vg.getChildCount() != 0) return false;
            resetPooledView(rec, this);
            vg.resetSurfaceBoundsForPool();
            boxPool[boxPoolCount++] = vg;
            return true;
        }

        ImageView obtainImageView(Context context) {
            if (imagePoolCount > 0) {
                ImageView iv = imagePool[--imagePoolCount];
                imagePool[imagePoolCount] = null;
                return iv;
            }
            ImageView iv = new ImageView(context);
            iv.setScaleType(ImageView.ScaleType.CENTER_INSIDE);
            return iv;
        }

        boolean recycleImageView(NodeRecord rec) {
            if (imagePoolCount >= imagePool.length) return false;
            ImageView iv = (ImageView) rec.view;
            resetPooledView(rec, this);
            /* Always clear imageTintList & colorFilter because tintM3Children may tint child ImageViews
             * without toggling the child's own DIRTY_IMAGE_TINT flag. */
            if ((rec.dirtyFlags & DIRTY_IMAGE_TINT) != 0 || iv.getImageTintList() != null) {
                iv.setImageTintList(null);
            }
            if (iv.getColorFilter() != null) iv.clearColorFilter();
            if (iv.getScaleType() != ImageView.ScaleType.CENTER_INSIDE) {
                iv.setScaleType(ImageView.ScaleType.CENTER_INSIDE);
            }
            imagePool[imagePoolCount++] = iv;
            return true;
        }

        PooledButton obtainButton(Context context, int defaultFontSizeQ4, float scaledDensity) {
            PooledButton b;
            if (buttonPoolCount > 0) {
                b = buttonPool[--buttonPoolCount];
                buttonPool[buttonPoolCount] = null;
            } else {
                b = new PooledButton(context);
            }
            b.applySize(defaultFontSizeQ4, scaledDensity);
            return b;
        }

        boolean recycleButton(NodeRecord rec) {
            if (buttonPoolCount >= buttonPool.length) return false;
            PooledButton b = (PooledButton) rec.view;
            resetPooledView(rec, this);
            b.resetText();
            buttonPool[buttonPoolCount++] = b;
            return true;
        }

        View obtainSpacerView(Context context) {
            if (spacerPoolCount > 0) {
                View sp = spacerPool[--spacerPoolCount];
                spacerPool[spacerPoolCount] = null;
                return sp;
            }
            return new View(context);
        }

        boolean recycleSpacerView(NodeRecord rec) {
            if (spacerPoolCount >= spacerPool.length) return false;
            resetPooledView(rec, this);
            spacerPool[spacerPoolCount++] = rec.view;
            return true;
        }

        NodeRecord obtainRecord(View view, int kind) {
            NodeRecord rec;
            if (recordPoolCount == 0) {
                rec = new NodeRecord(view, kind);
            } else {
                rec = recordPool[--recordPoolCount];
                recordPool[recordPoolCount] = null;
                rec.view = view;
                rec.kind = kind;
            }
            rec.incarnation = ++nextIncarnation;
            return rec;
        }

        void recycleRecord(NodeRecord rec) {
            if (recordPoolCount < recordPool.length && rec.kind != AmProtocol.VIEW_NATIVE) {
                // User-provided native factories can reenter the backend; don't reuse their records.
                rec.reset(null, 0);
                recordPool[recordPoolCount++] = rec;
            }
        }

        void trimHalf() {
            textViewPoolCount = trimArrayHalf(textViewPool, textViewPoolCount);
            boxPoolCount = trimArrayHalf(boxPool, boxPoolCount);
            imagePoolCount = trimArrayHalf(imagePool, imagePoolCount);
            buttonPoolCount = trimArrayHalf(buttonPool, buttonPoolCount);
            spacerPoolCount = trimArrayHalf(spacerPool, spacerPoolCount);
            recordPoolCount = trimArrayHalf(recordPool, recordPoolCount);
            bgDrawablePoolCount = trimArrayHalf(bgDrawablePool, bgDrawablePoolCount);
            outlinePoolCount = trimArrayHalf(outlinePool, outlinePoolCount);
        }

        private static int trimArrayHalf(Object[] arr, int count) {
            int keep = count >>> 1;
            if (keep < count) {
                java.util.Arrays.fill(arr, keep, count, null);
            }
            return keep;
        }

        int totalPooledCount() {
            return textViewPoolCount + boxPoolCount + imagePoolCount
                + buttonPoolCount + spacerPoolCount + recordPoolCount
                + bgDrawablePoolCount + outlinePoolCount;
        }

        void clear() {
            java.util.Arrays.fill(textViewPool, 0, textViewPoolCount, null);
            textViewPoolCount = 0;
            java.util.Arrays.fill(boxPool, 0, boxPoolCount, null);
            boxPoolCount = 0;
            java.util.Arrays.fill(imagePool, 0, imagePoolCount, null);
            imagePoolCount = 0;
            java.util.Arrays.fill(buttonPool, 0, buttonPoolCount, null);
            buttonPoolCount = 0;
            java.util.Arrays.fill(spacerPool, 0, spacerPoolCount, null);
            spacerPoolCount = 0;
            java.util.Arrays.fill(recordPool, 0, recordPoolCount, null);
            recordPoolCount = 0;
            java.util.Arrays.fill(bgDrawablePool, 0, bgDrawablePoolCount, null);
            bgDrawablePoolCount = 0;
            java.util.Arrays.fill(outlinePool, 0, outlinePoolCount, null);
            outlinePoolCount = 0;
        }
    }
}
