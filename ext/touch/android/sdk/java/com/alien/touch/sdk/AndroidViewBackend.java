package com.alien.touch.sdk;

import android.animation.ValueAnimator;
import android.app.Activity;
import android.content.Context;
import android.content.res.ColorStateList;
import android.content.res.Configuration;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Paint;
import android.graphics.Typeface;
import android.os.Build;
import android.os.Handler;
import android.os.Looper;
import android.text.Editable;
import android.text.Layout;
import android.text.StaticLayout;
import android.text.TextPaint;
import android.text.TextWatcher;
import android.util.DisplayMetrics;
import android.util.LruCache;
import android.util.TypedValue;
import android.view.Gravity;
import android.view.KeyEvent;
import android.view.View;
import android.view.ViewGroup;
import android.view.ViewOutlineProvider;
import android.view.Window;
import android.view.WindowInsetsController;
import android.view.accessibility.AccessibilityEvent;
import android.text.InputType;
import android.view.inputmethod.EditorInfo;
import android.widget.CompoundButton;
import android.widget.EditText;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.widget.ProgressBar;
import android.widget.Switch;
import android.widget.TextView;

import com.alien.touch.AlienImageLruCache;
import com.alien.touch.AlienImageUriValidator;
import com.alien.touch.AlienNativeRegistries;
import com.alien.touch.AlienNavTransition;
import com.alien.touch.AlienViewBackend;
import com.alien.touch.AmProtocol;
import com.alien.touch.sdk.AndroidViewTypes.AlienScrollView;
import com.alien.touch.sdk.AndroidViewTypes.DirtyImageCommit;
import com.alien.touch.sdk.AndroidViewTypes.NodeRecord;
import com.alien.touch.sdk.AndroidViewTypes.PooledButton;
import com.alien.touch.sdk.AndroidViewTypes.PooledTextView;
import com.alien.touch.sdk.AndroidViewTypes.TextFieldState;
import com.alien.touch.sdk.AndroidViewTypes.ToggleState;

import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.InputStream;
import java.util.HashMap;
import java.util.Set;
import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.LinkedBlockingQueue;
import java.util.concurrent.ThreadFactory;
import java.util.concurrent.ThreadPoolExecutor;
import java.util.concurrent.TimeUnit;
import java.util.concurrent.atomic.AtomicInteger;
import java.util.concurrent.atomic.AtomicLong;

/**
 * Full Android android.view backend for AlienTouch supporting exact q4
 * AlienLayoutViewGroup layout, virtualized rebased LAZY_LIST, SCROLL_VIEW,
 * TEXT_FIELD (with text_rev IME echo suppression & composing-safe updates),
 * TOGGLE (Switch), BUTTON, TEXT (with StaticLayout/TextPaint measurement),
 * IMAGE, PROGRESS (ProgressBar), SPACER, and synchronous PRESENT_STACK modal
 * overlays with back-button dismissal.
 *
 * Uses a single O(1) unboxed LongObjMap<NodeRecord> table to eliminate per-node
 * Long boxing and multi-map teardown leaks. Must be called exclusively on the
 * Android UI thread.
 */
public final class AndroidViewBackend implements AlienViewBackend {

    private boolean isDarkSurface = false;
    private boolean hasThemeInit = false;
    private boolean chromeDirty = false;
    private int applyBatchDepth = 0;
    private int dirtyImageCount = 0;

    private final AlienNativeRegistries.ViewRegistry<View> nativeViewRegistry =
        new AlienNativeRegistries.ViewRegistry<View>();
    private final AlienNativeRegistries.EffectRegistry nativeEffectRegistry =
        new AlienNativeRegistries.EffectRegistry();
    private long nextMountGen = 1L;
    private NativeEventListener nativeEventListener;

    public interface NativeEventListener {
        void onNativeEvent(long nodeId, long handlerId, int eventCode, int arg1U, int arg2,
                           String payload, long viewEpoch);
    }

    public AlienNativeRegistries.ViewRegistry<View> getNativeViewRegistry() {
        return nativeViewRegistry;
    }

    public AlienNativeRegistries.EffectRegistry getNativeEffectRegistry() {
        return nativeEffectRegistry;
    }

    public void setNativeEventListener(NativeEventListener listener) {
        this.nativeEventListener = listener;
    }

    private static final int DEFAULT_FONT_SIZE_Q4 = 14 * 16;
    private static final AtomicLong NEXT_BACKEND_INSTANCE_GEN = new AtomicLong(1L);

    private static final int ASSET_CACHE_MAX_BYTES = 24 * 1024 * 1024;
    private static final int ASSET_PREFETCH_LOOKAHEAD = 6;
    private static final int ASSET_NEGATIVE_CACHE_CAP = 512;
    private static final String[] ASSET_EXTS = new String[] { ".jpg", ".png", ".webp" };

    /** Immutable byte-size wrapper so LruCache.sizeOf() stays invariant even if a Bitmap is recycled. */
    private static final class CachedBitmap {
        final Bitmap bitmap;
        final int byteCount;
        CachedBitmap(Bitmap bitmap) {
            this.bitmap = bitmap;
            this.byteCount = Math.max(1, bitmap.getAllocationByteCount());
        }
    }

    /** Static thread factory (never captures Activity Context) for idle-timed-out asset prefetchers. */
    private static final class PrefetchThreadFactory implements ThreadFactory {
        private static final AtomicInteger NEXT_ID = new AtomicInteger(1);
        @Override
        public Thread newThread(Runnable r) {
            Thread t = new Thread(r, "alien-asset-prefetch-" + NEXT_ID.getAndIncrement());
            t.setDaemon(true);
            t.setPriority(Thread.NORM_PRIORITY - 1);
            return t;
        }
    }

    private final long instanceGen;
    private final Context context;
    private final Context appContext;
    private final FrameLayout rootContainer;
    private final FrameLayout mainLayer;
    private final AndroidViewModalPresenter modalPresenter;
    private final Object assetCacheLock = new Object();
    private static int computeAssetCacheBytes() {
        long maxHeap = Runtime.getRuntime().maxMemory();
        long budget = (maxHeap > 0L) ? (maxHeap / 8L) : ASSET_CACHE_MAX_BYTES;
        if (budget < 8L * 1024L * 1024L) budget = 8L * 1024L * 1024L;
        if (budget > ASSET_CACHE_MAX_BYTES) budget = ASSET_CACHE_MAX_BYTES;
        return (int) budget;
    }

    /** Byte-bounded bitmap cache (up to 24 MiB, scaled to process heap) capping scroll PSS cleanly. */
    private final LruCache<String, CachedBitmap> assetBitmapCache =
        new LruCache<String, CachedBitmap>(computeAssetCacheBytes()) {
            @Override
            protected int sizeOf(String key, CachedBitmap value) {
                return (value != null) ? value.byteCount : 1;
            }
        };
    private final ConcurrentHashMap<String, Boolean> inFlightAssetPrefetch = new ConcurrentHashMap<String, Boolean>();
    private final ConcurrentHashMap<String, Boolean> missingAssetCache = new ConcurrentHashMap<String, Boolean>();
    private ThreadPoolExecutor assetDecodeExecutor;
    private ThreadPoolExecutor assetPrefetchExecutor;
    private volatile boolean backendDestroyed = false;
    private final Thread uiThread;
    private final Handler uiHandler;
    private final AndroidWave3ImageLoader imageLoader;
    private int profile = AmProtocol.PROFILE_LEGACY_V1;
    private long liveCodeEpoch = 1L;
    private long liveViewEpoch = 0L;
    private final TextPaint measurePaint = new TextPaint(TextPaint.ANTI_ALIAS_FLAG);
    private final Paint.FontMetricsInt cachedFm = new Paint.FontMetricsInt();
    private int cachedFmFontSizeQ4 = -1;
    private boolean cachedFmBold = false;
    private float cachedFmScaledDensity = -1f;
    private int cachedSingleLineHeightPx = 0;

    private final AndroidViewTypes.ViewPool viewPool = new AndroidViewTypes.ViewPool();
    private final TextMeasureCache measureTextCache = new TextMeasureCache();
    private static final int MAX_DRAWABLE_ID_CACHE = 1024;
    private final HashMap<String, Integer> drawableIdCache = new HashMap<String, Integer>(64);
    private final AmProtocol.LongSet tintedChromeNodes = new AmProtocol.LongSet(8);
    private final AmProtocol.LongSet dirtyBackgroundNodes = new AmProtocol.LongSet(16);
    private final AmProtocol.LongSet pendingAssetNodes = new AmProtocol.LongSet(16);

    private float density;
    private float fontScale;
    private float scaledDensity;
    private long nextScrollBindIncarnation = 0L;

    private TapListener tapListener;
    private ScrollListener scrollListener;
    private TextChangeListener textChangeListener;
    private TextSubmitListener textSubmitListener;
    private ToggleListener toggleListener;
    private DismissModalListener dismissModalListener;
    private LongPressListener longPressListener;
    private SwipeListener swipeListener;
    private RefreshListener refreshListener;

    private final AmProtocol.LongObjMap<NodeRecord> nodes = new AmProtocol.LongObjMap<NodeRecord>(32);
    private long activeRootId = 0L;

    private final AndroidViewTypes.ScrollHost scrollHost = new AndroidViewTypes.ScrollHost() {
        @Override
        public int pxToQ4(int px) { return AndroidViewBackend.this.pxToQ4(px); }
        @Override
        public ScrollListener scrollListener() { return scrollListener; }
    };

    private final AndroidViewChromeStyle.ThemeSyncCallback themeSyncCallback =
        new AndroidViewChromeStyle.ThemeSyncCallback() {
            @Override
            public void onRootTheme(boolean dark) { syncSystemBarsForTheme(dark); }
        };

    private final AndroidViewChromeStyle.GestureHost gestureHost =
        new AndroidViewChromeStyle.GestureHost() {
            @Override
            public int pxToQ4(int px) { return AndroidViewBackend.this.pxToQ4(px); }
            @Override
            public Handler uiHandler() { return uiHandler; }
            @Override
            public AmProtocol.LongObjMap<NodeRecord> nodes() { return nodes; }
            @Override
            public LongPressListener longPressListener() { return longPressListener; }
            @Override
            public SwipeListener swipeListener() { return swipeListener; }
            @Override
            public RefreshListener refreshListener() { return refreshListener; }
        };

    private void checkUiThread() {
        if (Thread.currentThread() != uiThread) {
            throw new IllegalStateException("AndroidViewBackend must be accessed on the Android main UI thread");
        }
    }

    public AndroidViewBackend(Context context, FrameLayout rootContainer) {
        Looper main = Looper.getMainLooper();
        this.uiThread = (main != null) ? main.getThread() : null;
        checkUiThread();
        this.uiHandler = new Handler(main);
        this.instanceGen = NEXT_BACKEND_INSTANCE_GEN.getAndIncrement();
        this.context = context;
        this.appContext = (context.getApplicationContext() != null) ? context.getApplicationContext() : context;
        this.rootContainer = rootContainer;
        this.imageLoader = new AndroidWave3ImageLoader(context, this.instanceGen);
        DisplayMetrics dm = context.getResources().getDisplayMetrics();
        Configuration cfg = context.getResources().getConfiguration();
        this.density = (dm.density > 0f) ? dm.density : 1.0f;
        this.fontScale = (cfg != null && cfg.fontScale > 0f) ? cfg.fontScale : 1.0f;
        this.scaledDensity = this.density * this.fontScale;

        this.mainLayer = new FrameLayout(context);
        FrameLayout modalLayer = new FrameLayout(context);
        modalLayer.setVisibility(View.GONE);
        FrameLayout transitionOverlayLayer = new FrameLayout(context);
        transitionOverlayLayer.setVisibility(View.GONE);
        transitionOverlayLayer.setClickable(false);
        transitionOverlayLayer.setFocusable(false);
        transitionOverlayLayer.setImportantForAccessibility(
            View.IMPORTANT_FOR_ACCESSIBILITY_NO_HIDE_DESCENDANTS);

        rootContainer.removeAllViews();
        rootContainer.addView(mainLayer, new FrameLayout.LayoutParams(
            ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
        rootContainer.addView(modalLayer, new FrameLayout.LayoutParams(
            ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
        rootContainer.addView(transitionOverlayLayer, new FrameLayout.LayoutParams(
            ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));

        this.modalPresenter = new AndroidViewModalPresenter(
            context, rootContainer, mainLayer, modalLayer, transitionOverlayLayer,
            new AndroidViewModalPresenter.Host() {
                @Override
                public int q4ToPx(int q4) { return AndroidViewBackend.this.q4ToPx(q4); }
                @Override
                public int profile() { return profile; }
                @Override
                public long activeRootId() { return activeRootId; }
                @Override
                public AmProtocol.LongObjMap<NodeRecord> nodes() { return nodes; }
                @Override
                public DismissModalListener dismissModalListener() { return dismissModalListener; }
            });
    }

    /** Refresh density and Configuration.fontScale / scaledDensity; returns true if changed. */
    public boolean refreshConfiguration(Configuration newConfig) {
        checkUiThread();
        DisplayMetrics dm = context.getResources().getDisplayMetrics();
        Configuration cfg = (newConfig != null) ? newConfig : context.getResources().getConfiguration();
        float newDensity;
        if (newConfig != null && newConfig.densityDpi != Configuration.DENSITY_DPI_UNDEFINED
                && newConfig.densityDpi > 0) {
            newDensity = newConfig.densityDpi / (float) DisplayMetrics.DENSITY_DEFAULT;
        } else {
            newDensity = (dm.density > 0f) ? dm.density : this.density;
        }
        float newFontScale = (cfg != null && cfg.fontScale > 0f) ? cfg.fontScale : 1.0f;
        boolean changed = (Float.compare(newDensity, this.density) != 0)
            || (Float.compare(newFontScale, this.fontScale) != 0);
        this.density = newDensity;
        this.fontScale = newFontScale;
        this.scaledDensity = newDensity * newFontScale;
        if (changed) {
            measureTextCache.clear();
        }
        drawableIdCache.clear();
        return changed;
    }

    /** Resolve a drawable resource ID with an O(1) cache (misses cached as 0). */
    private int resolveDrawableId(String resName) {
        if (resName == null || resName.isEmpty()) {
            return 0;
        }
        Integer cached = drawableIdCache.get(resName);
        if (cached != null) {
            return cached.intValue();
        }
        int resId = context.getResources().getIdentifier(
            resName, "drawable", context.getPackageName());
        if (drawableIdCache.size() >= MAX_DRAWABLE_ID_CACHE) {
            drawableIdCache.clear();
        }
        drawableIdCache.put(resName, Integer.valueOf(resId));
        return resId;
    }

    /** Resolve an "icon:<name>" asset ID without per-bind String normalization on cache hits. */
    private int resolveIconDrawableId(String iconAssetId) {
        Integer cached = drawableIdCache.get(iconAssetId);
        if (cached != null) {
            return cached.intValue();
        }
        String resName = "ic_" + iconAssetId.substring(5).replace('.', '_');
        int resId = resolveDrawableId(resName);
        if (drawableIdCache.size() >= MAX_DRAWABLE_ID_CACHE) {
            drawableIdCache.clear();
        }
        drawableIdCache.put(iconAssetId, Integer.valueOf(resId));
        return resId;
    }

    public float getFontScale() {
        checkUiThread();
        return fontScale;
    }

    public float getScaledDensity() {
        checkUiThread();
        return scaledDensity;
    }

    public float fontQ4ToPx(int fontSizeQ4) {
        return AndroidViewTypes.fontQ4ToPx(fontSizeQ4, scaledDensity);
    }

    @Override
    public void setTapListener(TapListener listener) {
        checkUiThread();
        this.tapListener = listener;
    }

    @Override
    public void setScrollListener(ScrollListener listener) {
        checkUiThread();
        this.scrollListener = listener;
    }

    @Override
    public void setTextChangeListener(TextChangeListener listener) {
        checkUiThread();
        this.textChangeListener = listener;
    }

    @Override
    public void setTextSubmitListener(TextSubmitListener listener) {
        checkUiThread();
        this.textSubmitListener = listener;
    }

    @Override
    public void setToggleListener(ToggleListener listener) {
        checkUiThread();
        this.toggleListener = listener;
    }

    @Override
    public void setDismissModalListener(DismissModalListener listener) {
        checkUiThread();
        this.dismissModalListener = listener;
    }

    @Override
    public void setLongPressListener(LongPressListener listener) {
        checkUiThread();
        this.longPressListener = listener;
    }

    @Override
    public void setSwipeListener(SwipeListener listener) {
        checkUiThread();
        this.swipeListener = listener;
    }

    @Override
    public void setRefreshListener(RefreshListener listener) {
        checkUiThread();
        this.refreshListener = listener;
    }

    @Override
    public void setProfile(int profile) {
        checkUiThread();
        this.profile = profile;
    }

    /** Configure immutable HTTPS host/exact-path allowlist for Wave 3 IMAGE views. */
    public void setImageHttpsAllowlist(Set<String> hosts, Set<String> exactPaths) {
        checkUiThread();
        imageLoader.setHttpsAllowlist(hosts, exactPaths);
    }

    /** Cancel and free any active post-commit navigation transition overlay (resize/background/teardown). */
    public void cancelNavTransitionOverlay() {
        checkUiThread();
        modalPresenter.cancelNavTransitionOverlay();
    }

    /** Trim cached bitmaps, pooled views, and measure caches in response to onTrimMemory(level). */
    public void onTrimMemory(int level) {
        checkUiThread();
        synchronized (assetCacheLock) {
            if (level >= 40) {
                assetBitmapCache.evictAll();
            } else if (level >= 15) {
                assetBitmapCache.trimToSize(assetBitmapCache.maxSize() / 2);
            }
        }
        if (level >= 40) {
            clearViewPools();
        } else if (level >= 15) {
            viewPool.trimHalf();
            measureTextCache.clear();
        }
    }

    /** Shut down background image workers and release all resources on Activity destroy. */
    public void destroy() {
        checkUiThread();
        ThreadPoolExecutor decodeExec;
        ThreadPoolExecutor prefetchExec;
        synchronized (assetCacheLock) {
            backendDestroyed = true;
            decodeExec = assetDecodeExecutor;
            assetDecodeExecutor = null;
            prefetchExec = assetPrefetchExecutor;
            assetPrefetchExecutor = null;
            inFlightAssetPrefetch.clear();
            missingAssetCache.clear();
            assetBitmapCache.evictAll();
        }
        if (decodeExec != null) {
            decodeExec.shutdownNow();
        }
        if (prefetchExec != null) {
            prefetchExec.shutdownNow();
        }
        pendingAssetNodes.clear();
        tintedChromeNodes.clear();
        clearViewPools();
        modalPresenter.cancelNavTransitionOverlay();
        imageLoader.tearDown();
    }

    public int q4ToPx(int q4) {
        return Math.round((q4 / 16.0f) * density);
    }

    public int q4ToPxLong(long q4) {
        long clamped = AmProtocol.clampLong(q4, -536870912L, 536870911L);
        return q4ToPx((int) clamped);
    }

    public int pxToQ4(int px) {
        return Math.round((px / density) * 16.0f);
    }

    public int scaleQ4() {
        return Math.max(AmProtocol.AM_SCALE_Q4_MIN,
            Math.min(AmProtocol.AM_SCALE_Q4_MAX, Math.round(density * 16.0f)));
    }

    /** Read-only inspection. The Android ID and View instance may be reused after unmount. */
    public View getMountedView(long nodeId) {
        checkUiThread();
        NodeRecord rec = nodes.get(nodeId);
        return (rec != null) ? rec.view : null;
    }

    public int getMountedViewCount() {
        checkUiThread();
        return nodes.size();
    }

    /**
     * Handle Android hardware/gesture Back press: if a PRESENT_STACK overlay is
     * mounted, dispatches EV_DISMISS_MODAL for the topmost entry and returns true;
     * otherwise returns false so the Activity can perform default back handling.
     */
    public boolean handleBackPressed() {
        checkUiThread();
        return modalPresenter.handleBackPressed();
    }

    private boolean hasTintedChromeAncestor(View view) {
        if (view == null || tintedChromeNodes.isEmpty()) return false;
        final int tcap = tintedChromeNodes.capacity();
        android.view.ViewParent p = view.getParent();
        while (p instanceof View && p != rootContainer) {
            View pv = (View) p;
            for (int i = 0; i < tcap; i++) {
                if (!tintedChromeNodes.isSlotOccupied(i)) continue;
                NodeRecord r = nodes.get(tintedChromeNodes.keyAt(i));
                if (r != null && r.view == pv && AndroidViewTypes.isTintedChromeRole(r.chromeRole)) {
                    return true;
                }
            }
            p = pv.getParent();
        }
        return false;
    }

    private void markBackgroundDirty(long nodeId, NodeRecord rec) {
        if (applyBatchDepth > 0) {
            if (!rec.bgDirty) {
                rec.bgDirty = true;
                dirtyBackgroundNodes.add(nodeId);
            }
            return;
        }
        AndroidViewChromeStyle.applyBackground(rec, viewPool);
    }

    private void flushDirtyBackgrounds() {
        if (dirtyBackgroundNodes.isEmpty()) {
            return;
        }
        int cap = dirtyBackgroundNodes.capacity();
        for (int i = 0; i < cap; i++) {
            if (!dirtyBackgroundNodes.isSlotOccupied(i)) continue;
            NodeRecord rec = nodes.get(dirtyBackgroundNodes.keyAt(i));
            if (rec != null && rec.bgDirty) {
                AndroidViewChromeStyle.applyBackground(rec, viewPool);
            }
        }
        dirtyBackgroundNodes.clear();
    }

    @Override
    public void beginApplyBatch() {
        checkUiThread();
        applyBatchDepth++;
    }

    private void flushPendingAssetLoads() {
        if (pendingAssetNodes.isEmpty()) {
            return;
        }
        int cap = pendingAssetNodes.capacity();
        for (int i = 0; i < cap; i++) {
            if (!pendingAssetNodes.isSlotOccupied(i)) continue;
            long nodeId = pendingAssetNodes.keyAt(i);
            NodeRecord rec = nodes.get(nodeId);
            if (rec != null && rec.view instanceof ImageView && !rec.isIcon
                    && rec.assetId != null && !rec.assetId.isEmpty()
                    && !rec.assetId.startsWith("icon:")) {
                loadBundledAssetAsync(nodeId, rec, rec.assetId);
            }
        }
        pendingAssetNodes.clear();
    }

    @Override
    public void endApplyBatch() {
        checkUiThread();
        if (applyBatchDepth > 0) {
            applyBatchDepth--;
        }
        if (applyBatchDepth == 0) {
            flushDirtyBackgrounds();
            flushPendingAssetLoads();
        }
    }

    private void applyChromeRole(long nodeId, NodeRecord rec, String role) {
        String oldRole = rec.chromeRole;
        boolean sameRole = role.equals(oldRole);
        boolean wasTinted = AndroidViewTypes.isTintedChromeRole(oldRole);
        boolean wasChrome = (oldRole != null && !oldRole.isEmpty());
        boolean nowTinted = AndroidViewTypes.isTintedChromeRole(role);
        if (!sameRole && wasChrome) {
            if (wasTinted) {
                AndroidViewChromeStyle.clearM3ChildTints(rec.view, nodes);
            }
            AndroidViewChromeStyle.restoreAppChromeProps(rec, oldRole);
        }
        if (nowTinted) {
            tintedChromeNodes.add(nodeId);
            chromeDirty = true;
        } else {
            tintedChromeNodes.remove(nodeId);
            if (wasTinted && !tintedChromeNodes.isEmpty()) {
                chromeDirty = true;
            }
        }
        if (AndroidViewChromeStyle.applyChromeRole(rec, role, isDarkSurface, density, themeSyncCallback, nodes)
                || (!sameRole && wasChrome)) {
            markBackgroundDirty(nodeId, rec);
        }
    }

    private void syncSystemBarsForTheme(boolean dark) {
        boolean changed = (!hasThemeInit || isDarkSurface != dark);
        hasThemeInit = true;
        isDarkSurface = dark;
        if (!changed) {
            return;
        }
        int navColor = dark ? 0xFF1D1B20 : 0xFFF3EDF7;
        rootContainer.setBackgroundColor(navColor);
        if (context instanceof Activity && Build.VERSION.SDK_INT >= 30) {
            Window win = ((Activity) context).getWindow();
            if (win != null && win.getDecorView() != null) {
                WindowInsetsController ctrl = win.getDecorView().getWindowInsetsController();
                if (ctrl != null) {
                    int mask = WindowInsetsController.APPEARANCE_LIGHT_STATUS_BARS
                        | WindowInsetsController.APPEARANCE_LIGHT_NAVIGATION_BARS;
                    ctrl.setSystemBarsAppearance(dark ? 0 : mask, mask);
                }
            }
        }
        chromeDirty = true;
        int cap = nodes.capacity();
        for (int i = 0; i < cap; i++) {
            if (!nodes.isSlotOccupied(i)) continue;
            long nid = nodes.keyAt(i);
            NodeRecord r = nodes.valueAt(i);
            if (r != null && r.chromeRole != null && !"chrome:root".equals(r.chromeRole)) {
                applyChromeRole(nid, r, r.chromeRole);
            }
        }
    }

    private void clearViewPools() {
        viewPool.clear();
        measureTextCache.clear();
        drawableIdCache.clear();
    }

    @Override
    public void createView(final long id, int kind) {
        checkUiThread();
        View v;
        AlienScrollView svRef = null;
        TextFieldState tfRef = null;
        ToggleState tgRef = null;

        switch (kind) {
            case AmProtocol.VIEW_BUTTON: {
                v = viewPool.obtainButton(context, DEFAULT_FONT_SIZE_Q4, scaledDensity);
                break;
            }
            case AmProtocol.VIEW_TEXT: {
                v = viewPool.obtainTextView(context, DEFAULT_FONT_SIZE_Q4, scaledDensity);
                break;
            }
            case AmProtocol.VIEW_TEXT_FIELD: {
                final EditText et = new EditText(context);
                et.setSingleLine(true);
                et.setTextSize(TypedValue.COMPLEX_UNIT_PX, fontQ4ToPx(224));
                et.setImeOptions(EditorInfo.IME_ACTION_DONE);
                et.setFilters(new android.text.InputFilter[] {
                    new android.text.InputFilter() {
                        @Override
                        public CharSequence filter(CharSequence source, int start, int end,
                                                   android.text.Spanned dest, int dstart, int dend) {
                            return AmProtocol.utf8EditExceeds(dest, dstart, dend, source, start, end,
                                    AmProtocol.AM_STR_MAX_BYTES)
                                ? dest.subSequence(dstart, dend) : null;
                        }
                    }
                });
                final TextFieldState st = new TextFieldState();
                tfRef = st;
                et.addTextChangedListener(new TextWatcher() {
                    @Override
                    public void beforeTextChanged(CharSequence s, int start, int count, int after) {}

                    @Override
                    public void onTextChanged(CharSequence s, int start, int before, int count) {}

                    @Override
                    public void afterTextChanged(Editable s) {
                        if (st.suppressCallback || st.changeHandlerId == 0L || textChangeListener == null) {
                            return;
                        }
                        textChangeListener.onTextChange(id, st.changeHandlerId, s.toString(), st.viewEpoch);
                    }
                });
                et.setOnEditorActionListener(new TextView.OnEditorActionListener() {
                    @Override
                    public boolean onEditorAction(TextView tv, int actionId, KeyEvent event) {
                        boolean submit = actionId == EditorInfo.IME_ACTION_DONE
                            || actionId == EditorInfo.IME_ACTION_GO
                            || actionId == EditorInfo.IME_ACTION_SEARCH
                            || actionId == EditorInfo.IME_ACTION_SEND
                            || (event != null && event.getKeyCode() == KeyEvent.KEYCODE_ENTER
                                && event.getAction() == KeyEvent.ACTION_UP);
                        if (submit && textSubmitListener != null) {
                            long ep = (st.submitHandlerId != 0L) ? st.submitViewEpoch : st.viewEpoch;
                            textSubmitListener.onTextSubmit(
                                id, st.submitHandlerId, tv.getText().toString(), ep);
                            return true;
                        }
                        return false;
                    }
                });
                v = et;
                break;
            }
            case AmProtocol.VIEW_TOGGLE: {
                Switch sw = new Switch(context);
                final ToggleState ts = new ToggleState();
                tgRef = ts;
                sw.setOnCheckedChangeListener(new CompoundButton.OnCheckedChangeListener() {
                    @Override
                    public void onCheckedChanged(CompoundButton buttonView, boolean isChecked) {
                        if (ts.suppressCallback || ts.handlerId == 0L || toggleListener == null) {
                            return;
                        }
                        toggleListener.onToggle(id, ts.handlerId, isChecked, ts.viewEpoch);
                    }
                });
                v = sw;
                break;
            }
            case AmProtocol.VIEW_IMAGE: {
                v = viewPool.obtainImageView(context);
                break;
            }
            case AmProtocol.VIEW_SCROLL_VIEW: {
                FrameLayout host = new FrameLayout(context);
                host.setClipChildren(true);
                host.setClipToPadding(true);
                host.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_NO);
                AlienScrollView sv = new AlienScrollView(context, scrollHost, id, false, ++nextScrollBindIncarnation);
                host.addView(sv, new FrameLayout.LayoutParams(
                    ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
                svRef = sv;
                v = host;
                break;
            }
            case AmProtocol.VIEW_LAZY_LIST: {
                FrameLayout host = new FrameLayout(context);
                host.setClipChildren(true);
                host.setClipToPadding(true);
                host.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_NO);
                AlienScrollView lv = new AlienScrollView(context, scrollHost, id, true, ++nextScrollBindIncarnation);
                host.addView(lv, new FrameLayout.LayoutParams(
                    ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
                svRef = lv;
                v = host;
                break;
            }
            case AmProtocol.VIEW_SPACER: {
                v = viewPool.obtainSpacerView(context);
                break;
            }
            case AmProtocol.VIEW_NATIVE: {
                FrameLayout host = new FrameLayout(context);
                host.setClipChildren(true);
                v = host;
                break;
            }
            case AmProtocol.VIEW_BOX:
            case AmProtocol.VIEW_VSTACK:
            case AmProtocol.VIEW_HSTACK:
            case AmProtocol.VIEW_ZSTACK:
            default: {
                v = viewPool.obtainLayoutGroup(context);
                break;
            }
        }
        if (nodes.get(id) != null) {
            destroyView(id);
        }
        if (v.getId() == View.NO_ID) v.setId(View.generateViewId());
        NodeRecord rec = viewPool.obtainRecord(v, kind);
        rec.scrollView = svRef;
        rec.textField = tfRef;
        rec.toggle = tgRef;
        nodes.put(id, rec);
    }

    @Override
    public void destroyView(long id) {
        checkUiThread();
        NodeRecord rec = nodes.remove(id);
        if (rec == null) {
            return;
        }
        tintedChromeNodes.remove(id);
        pendingAssetNodes.remove(id);
        if (rec.bgDirty) {
            rec.bgDirty = false;
            dirtyBackgroundNodes.remove(id);
        }
        if (rec.kind == AmProtocol.VIEW_NATIVE) {
            destroyNativeHostedView(rec);
        }
        if (rec.kind == AmProtocol.VIEW_IMAGE) {
            cancelAndUnpinNodeImage(id, rec);
            AndroidViewTypes.clearNodeImage(rec);
        }
        retireNodeViewCallbacks(rec);
        if (rec.refreshSpinner != null) {
            if (rec.refreshSpinner.getParent() instanceof ViewGroup) {
                ((ViewGroup) rec.refreshSpinner.getParent()).removeView(rec.refreshSpinner);
            }
            rec.refreshSpinner = null;
        }
        if (rec.scrollView != null) AndroidViewTypes.retireScrollView(rec.scrollView);
        if (rec.textField != null) {
            rec.textField.suppressCallback = true;
            rec.textField.desiredFocused = false;
            if (rec.view instanceof EditText) {
                ((EditText) rec.view).clearComposingText();
            }
        }
        if (rec.toggle != null) {
            rec.toggle.suppressCallback = true;
        }
        if (rec.view.hasFocus()) {
            rec.view.clearFocus();
        }
        if (rec.view.getParent() instanceof ViewGroup) {
            ((ViewGroup) rec.view.getParent()).removeView(rec.view);
        }
        boolean viewRecycled = false;
        if (rec.view.getParent() == null) {
            if (rec.kind == AmProtocol.VIEW_TEXT) {
                viewRecycled = viewPool.recycleTextView(rec);
            } else if (rec.kind == AmProtocol.VIEW_IMAGE) {
                viewRecycled = viewPool.recycleImageView(rec);
            } else if (rec.kind == AmProtocol.VIEW_BUTTON) {
                viewRecycled = viewPool.recycleButton(rec);
            } else if (rec.kind == AmProtocol.VIEW_SPACER) {
                viewRecycled = viewPool.recycleSpacerView(rec);
            } else if (!rec.hasSyntheticChild && rec.view instanceof AlienLayoutViewGroup) {
                viewRecycled = viewPool.recycleLayoutGroup(rec);
            }
        }
        if (!viewRecycled) {
            viewPool.releaseUnpooledDecorations(rec);
        }
        viewPool.recycleRecord(rec);
    }

    private void retireNodeViewCallbacks(NodeRecord rec) {
        AndroidViewChromeStyle.cancelLongPress(uiHandler, rec);
        View target = AndroidViewTypes.semanticView(rec);
        if (rec.gestureListener != null) {
            rec.gestureListener = null;
            target.setOnTouchListener(null);
        }
        if (rec.hasBoundTap) target.setOnClickListener(null);
        if ((rec.dirtyFlags & AndroidViewTypes.DIRTY_A11Y_DELEGATE) != 0) target.setAccessibilityDelegate(null);
        AndroidViewChromeStyle.cancelTransformAnimation(rec);
        AndroidViewChromeStyle.cancelAlphaAnimation(rec);
    }

    @Override
    public void setRoot(long id) {
        checkUiThread();
        activeRootId = id;
        mainLayer.removeAllViews();
        NodeRecord rec = nodes.get(id);
        if (rec != null) {
            if (rec.view.getParent() instanceof ViewGroup) {
                ((ViewGroup) rec.view.getParent()).removeView(rec.view);
            }
            mainLayer.addView(rec.view);
        }
    }

    @Override
    public void presentStackWithTransition(PresentationEntry[] entries,
                                           AlienNavTransition.TransitionPlan transition) {
        checkUiThread();
        modalPresenter.presentStackWithTransition(entries, transition);
    }

    @Override
    public void presentStackEntries(PresentationEntry[] entries) {
        checkUiThread();
        modalPresenter.presentStackEntries(entries);
    }

    @Override
    public void onCandidateAborted() {
        checkUiThread();
        applyBatchDepth = 0;
        pendingAssetNodes.clear();
        /* Flush any staged background writes so View state stays consistent with NodeRecord fields
         * even if a caller aborts without calling clearAll(). */
        flushDirtyBackgrounds();
        modalPresenter.onCandidateAborted();
        if (dirtyImageCount > 0) {
            int cap = nodes.capacity();
            for (int i = 0; i < cap; i++) {
                if (!nodes.isSlotOccupied(i)) continue;
                NodeRecord rec = nodes.valueAt(i);
                rec.pendingImageKey = null;
                rec.imageDirty = false;
            }
            dirtyImageCount = 0;
        }
    }

    @Override
    public void onCommitPublished(final long codeEpoch, final long viewEpoch, final long frameSeq) {
        checkUiThread();
        applyBatchDepth = 0;
        flushDirtyBackgrounds();
        flushPendingAssetLoads();
        if (chromeDirty) {
            chromeDirty = false;
            if (!tintedChromeNodes.isEmpty()) {
                final int tint = isDarkSurface ? 0xFFE8DEF8 : 0xFF1D192B;
                final ColorStateList tintList = isDarkSurface
                    ? AndroidViewTypes.M3_TINT_DARK : AndroidViewTypes.M3_TINT_LIGHT;
                final int tcap = tintedChromeNodes.capacity();
                for (int i = 0; i < tcap; i++) {
                    if (!tintedChromeNodes.isSlotOccupied(i)) continue;
                    NodeRecord r = nodes.get(tintedChromeNodes.keyAt(i));
                    if (r != null && AndroidViewTypes.isTintedChromeRole(r.chromeRole)) {
                        AndroidViewChromeStyle.tintM3Children(r.view, tint, tintList, nodes);
                    }
                }
            }
        }
        this.liveCodeEpoch = codeEpoch;
        this.liveViewEpoch = viewEpoch;
        modalPresenter.launchPendingNavTransitionOverlay();
        modalPresenter.onCommitPublished();
        long focusRootId = modalPresenter.consumePendingFocusRootId();
        if (focusRootId != 0L) {
            NodeRecord target = nodes.get(focusRootId);
            if (target != null) {
                AndroidViewTypes.semanticView(target).sendAccessibilityEvent(AccessibilityEvent.TYPE_VIEW_FOCUSED);
            }
        }
        if (profile != AmProtocol.PROFILE_WAVE3_V1 || dirtyImageCount <= 0) return;
        dirtyImageCount = 0;
        java.util.ArrayList<DirtyImageCommit> dirty = null;
        int cap = nodes.capacity();
        /* Phase 1: commit new keys and immediately pin cache hits before releasing old keys,
         * so sibling swaps in one commit never spuriously cancel or evict a shared key. */
        for (int i = 0; i < cap; i++) {
            if (!nodes.isSlotOccupied(i)) continue;
            final long nodeId = nodes.keyAt(i);
            final NodeRecord rec = nodes.valueAt(i);
            if (rec.kind != AmProtocol.VIEW_IMAGE || !rec.imageDirty) continue;
            rec.imageDirty = false;
            AlienImageLruCache.Key oldKey = rec.committedImageKey;
            AlienImageLruCache.Key newKey = rec.pendingImageKey;
            boolean wasPinned = rec.imagePinned;
            rec.pendingImageKey = null;
            rec.committedImageKey = newKey;
            rec.imagePinned = false;
            DirtyImageCommit entry = new DirtyImageCommit(nodeId, rec, oldKey, newKey, wasPinned);
            if (newKey != null) {
                rec.imageRequestGen = imageLoader.nextRequestGen();
                Bitmap cached = imageLoader.lookupPinned(newKey);
                if (cached != null && rec.view instanceof ImageView) {
                    rec.imagePinned = true;
                    AndroidViewTypes.setNodeImageBitmap(rec, cached);
                    entry.hitCache = true;
                }
            }
            if (dirty == null) {
                dirty = new java.util.ArrayList<DirtyImageCommit>(4);
            }
            dirty.add(entry);
        }
        if (dirty == null) return;
        /* Phase 2: release old keys now that all committedImageKeys are updated (draining waiting queue). */
        for (int i = 0; i < dirty.size(); i++) {
            DirtyImageCommit entry = dirty.get(i);
            if (entry.oldKey == null) continue;
            boolean cancel = !hasOtherCommittedImageRef(entry.nodeId, entry.oldKey);
            if (entry.wasPinned && cancel) {
                imageLoader.cancelAndUnpin(entry.oldKey);
            } else if (entry.wasPinned) {
                imageLoader.unpinOnly(entry.oldKey);
            } else if (cancel) {
                imageLoader.cancelInFlightOnly(entry.oldKey);
            }
        }
        /* Phase 3: apply placeholders and enqueue cache misses off-Looper. */
        for (int i = 0; i < dirty.size(); i++) {
            final DirtyImageCommit entry = dirty.get(i);
            if (entry.hitCache) continue;
            final NodeRecord rec = entry.rec;
            applyImagePlaceholderIfReady(rec);
            if (entry.newKey == null) continue;
            final long reqGen = rec.imageRequestGen;
            imageLoader.enqueuePostCommit(codeEpoch, viewEpoch, entry.nodeId, reqGen, entry.newKey,
                new AndroidWave3ImageLoader.PublishCallback() {
                    @Override
                    public void onBitmapReady(long ig, long ce, long ve, long nid, long rg,
                                              AlienImageLruCache.Key k, Bitmap bitmap) {
                        if (ig != instanceGen || ce != liveCodeEpoch || ve != liveViewEpoch) {
                            return;
                        }
                        NodeRecord cur = nodes.get(nid);
                        if (cur == null || cur.kind != AmProtocol.VIEW_IMAGE
                                || cur.imageRequestGen != rg
                                || cur.committedImageKey == null
                                || !cur.committedImageKey.equals(k)) {
                            return;
                        }
                        if (bitmap != null && !bitmap.isRecycled() && cur.view instanceof ImageView) {
                            cur.imagePinned = imageLoader.pinIfResident(k);
                            AndroidViewTypes.setNodeImageBitmap(cur, bitmap);
                        }
                    }
                });
        }
    }

    private boolean hasOtherCommittedImageRef(long skipNodeId, AlienImageLruCache.Key key) {
        if (key == null) return false;
        int cap = nodes.capacity();
        for (int i = 0; i < cap; i++) {
            if (!nodes.isSlotOccupied(i)) continue;
            long otherId = nodes.keyAt(i);
            if (otherId == skipNodeId) continue;
            NodeRecord other = nodes.valueAt(i);
            if (other != null && other.kind == AmProtocol.VIEW_IMAGE
                    && key.equals(other.committedImageKey)) {
                return true;
            }
        }
        return false;
    }

    private void cancelAndUnpinNodeImage(long nodeId, NodeRecord rec) {
        if (rec == null) return;
        rec.imageRequestGen = imageLoader.nextRequestGen();
        rec.pendingAssetBucketPx = 0;
        rec.hasBundledAsset = false;
        AlienImageLruCache.Key oldKey = rec.committedImageKey;
        rec.committedImageKey = null;
        if (oldKey != null) {
            boolean unpin = rec.imagePinned;
            rec.imagePinned = false;
            boolean cancel = !hasOtherCommittedImageRef(nodeId, oldKey);
            if (unpin && cancel) {
                imageLoader.cancelAndUnpin(oldKey);
            } else if (unpin) {
                imageLoader.unpinOnly(oldKey);
            } else if (cancel) {
                imageLoader.cancelInFlightOnly(oldKey);
            }
        }
        rec.pendingImageKey = null;
        if (rec.imageDirty) {
            rec.imageDirty = false;
            dirtyImageCount--;
        }
    }

    private void applyImagePlaceholderIfReady(NodeRecord rec) {
        if (!(rec.view instanceof ImageView)) return;
        if (rec.imagePlaceholder != null && !rec.imagePlaceholder.isEmpty()
                && AlienImageUriValidator.isValidAssetId(rec.imagePlaceholder)) {
            int resId = resolveDrawableId(rec.imagePlaceholder);
            if (resId != 0) {
                AndroidViewTypes.setNodeImageResource(rec, resId);
                return;
            }
        }
        AndroidViewTypes.clearNodeImage(rec);
    }

    private void stageNodeImageCandidate(NodeRecord rec) {
        if (profile != AmProtocol.PROFILE_WAVE3_V1 || rec == null || rec.kind != AmProtocol.VIEW_IMAGE) {
            return;
        }
        String canonical = null;
        if (!rec.imageUri.isEmpty()) {
            canonical = AlienImageUriValidator.canonicalImageCacheKey(rec.imageUri);
        } else if (!rec.assetId.isEmpty()) {
            canonical = AlienImageUriValidator.canonicalBundleAssetKey(rec.assetId);
        }
        int targetLong = AlienImageLruCache.targetLongSide(rec.frameWQ4, rec.frameHQ4, scaleQ4());
        AlienImageLruCache.Key nextKey = (canonical != null && targetLong > 0)
            ? new AlienImageLruCache.Key(canonical, targetLong, imageLoader.getPolicyGeneration())
            : null;
        boolean changed = (nextKey == null)
            ? (rec.committedImageKey != null)
            : !nextKey.equals(rec.committedImageKey);
        if (changed) {
            /* Pass 2 prepares candidate and clears old image without launching any background job. */
            applyImagePlaceholderIfReady(rec);
            rec.pendingImageKey = nextKey;
            if (!rec.imageDirty) {
                rec.imageDirty = true;
                dirtyImageCount++;
            }
        }
    }

    private ViewGroup resolveChildHost(long parentId) {
        NodeRecord rec = nodes.get(parentId);
        if (rec == null) {
            return null;
        }
        if (rec.scrollView != null) {
            return rec.scrollView.surface;
        }
        return (rec.view instanceof ViewGroup) ? (ViewGroup) rec.view : null;
    }

    @Override
    public void insertChild(long parentId, long childId, int index) {
        checkUiThread();
        NodeRecord parentRec = nodes.get(parentId);
        if (parentRec != null && !tintedChromeNodes.isEmpty()
                && (AndroidViewTypes.isTintedChromeRole(parentRec.chromeRole)
                    || hasTintedChromeAncestor(parentRec.view))) {
            chromeDirty = true;
        }
        ViewGroup vg = resolveChildHost(parentId);
        NodeRecord childRec = nodes.get(childId);
        if (vg == null || childRec == null) {
            return;
        }
        View child = childRec.view;
        if (child.getParent() instanceof ViewGroup) {
            ((ViewGroup) child.getParent()).removeView(child);
        }
        int clamped = Math.max(0, Math.min(index, vg.getChildCount()));
        vg.addView(child, clamped);
    }

    @Override
    public void removeChild(long parentId, long childId) {
        checkUiThread();
        NodeRecord parentRec = nodes.get(parentId);
        ViewGroup vg = resolveChildHost(parentId);
        NodeRecord childRec = nodes.get(childId);
        if (vg != null && childRec != null) {
            boolean wasInTintedChrome = parentRec != null && !tintedChromeNodes.isEmpty()
                && !AndroidViewTypes.isTintedChromeRole(childRec.chromeRole)
                && (AndroidViewTypes.isTintedChromeRole(parentRec.chromeRole)
                    || hasTintedChromeAncestor(parentRec.view));
            vg.removeView(childRec.view);
            if (wasInTintedChrome) {
                AndroidViewChromeStyle.clearM3ChildTints(childRec.view, nodes);
            }
        }
    }

    @Override
    public void moveChild(long parentId, long childId, int toIndex) {
        checkUiThread();
        removeChild(parentId, childId);
        insertChild(parentId, childId, toIndex);
    }

    @Override
    public void setFrame(long id, int xQ4, int yQ4, int wQ4, int hQ4) {
        checkUiThread();
        NodeRecord rec = nodes.get(id);
        if (rec == null) {
            return;
        }
        View v = rec.view;
        int xPx = q4ToPx(xQ4);
        int yPx = q4ToPx(yQ4);
        int wPx = Math.max(0, q4ToPx(wQ4));
        int hPx = Math.max(0, q4ToPx(hQ4));
        /* ALIEN-UI-DESIGN §2.2.B: lazy centered pivot — Android's implicit pivot
         * is already centered after layout; only pin an explicit RenderNode pivot
         * when a non-identity scale/rotate transform is active or already pinned. */
        if (!rec.hasInitialFrame || rec.frameWQ4 != wQ4 || rec.frameHQ4 != hQ4
                || rec.frameDensity != density) {
            rec.hasInitialFrame = true;
            rec.frameWQ4 = wQ4;
            rec.frameHQ4 = hQ4;
            rec.frameDensity = density;
            if (rec.scaleQ8 != 256 || rec.rotateQ4 != 0
                    || (rec.dirtyFlags & AndroidViewTypes.DIRTY_PIVOT) != 0) {
                v.setPivotX(wPx * 0.5f);
                v.setPivotY(hPx * 0.5f);
                rec.dirtyFlags |= AndroidViewTypes.DIRTY_PIVOT;
            }
        }
        if (rec.kind == AmProtocol.VIEW_IMAGE) {
            stageNodeImageCandidate(rec);
            if (profile != AmProtocol.PROFILE_WAVE3_V1 && !rec.isIcon
                    && rec.assetId != null && !rec.assetId.isEmpty()
                    && !rec.assetId.startsWith("icon:")
                    && !pendingAssetNodes.contains(id)
                    && rec.hasBundledAsset) {
                int wantBucket = computeAssetBucketPx(rec);
                int activeBucket = Math.max(rec.loadedAssetBucketPx, rec.pendingAssetBucketPx);
                if (wantBucket > activeBucket) {
                    if (applyBatchDepth > 0) {
                        pendingAssetNodes.add(id);
                    } else {
                        loadBundledAssetAsync(id, rec, rec.assetId);
                    }
                }
            }
        }

        AlienScrollView sv = rec.scrollView;
        if (sv != null) {
            boolean widthChanged = (sv.viewportWPx != wPx);
            sv.viewportHQ4 = hQ4;
            sv.viewportWPx = wPx;
            if (!sv.isLazyList && sv.contentHQ4 > 0L) {
                sv.surface.setSurfaceBounds(wPx, q4ToPxLong(sv.contentHQ4), 0L, 0L);
            } else if (sv.isLazyList && sv.hasListWindow && widthChanged) {
                /* Sol M-2: Refresh lazy surface width whenever LAZY_LIST container width changes. */
                sv.surface.setSurfaceBounds(wPx, sv.lastSurfaceHPx, sv.logicalBaseYQ4, sv.windowOriginYQ4);
            }
        }

        if (v.getParent() instanceof AlienLayoutViewGroup) {
            AlienLayoutViewGroup.setChildFrame(v, xPx, yPx, wPx, hPx);
        } else {
            ViewGroup.LayoutParams existing = v.getLayoutParams();
            if (existing instanceof FrameLayout.LayoutParams) {
                FrameLayout.LayoutParams lp = (FrameLayout.LayoutParams) existing;
                int targetGravity = Gravity.TOP | Gravity.LEFT;
                if (lp.width == wPx && lp.height == hPx
                        && lp.leftMargin == xPx && lp.topMargin == yPx
                        && lp.gravity == targetGravity) {
                    return;
                }
                lp.width = wPx;
                lp.height = hPx;
                lp.leftMargin = xPx;
                lp.topMargin = yPx;
                lp.gravity = targetGravity;
                v.setLayoutParams(lp);
            } else {
                FrameLayout.LayoutParams lp = new FrameLayout.LayoutParams(wPx, hPx, Gravity.TOP | Gravity.LEFT);
                lp.leftMargin = xPx;
                lp.topMargin = yPx;
                v.setLayoutParams(lp);
            }
        }
    }

    @Override
    public void setListWindow(long nodeId, long listId, long totalItems, int itemHQ4,
                              long firstIdx, long endIdx, long logicalBaseYQ4,
                              long windowOriginYQ4, long restoreScrollYQ4,
                              long scrollGen, long jumpSeq) {
        checkUiThread();
        NodeRecord rec = nodes.get(nodeId);
        AlienScrollView sv = (rec != null) ? rec.scrollView : null;
        if (sv == null) {
            return;
        }
        long contentHQ4 = totalItems * (long) itemHQ4;
        long sPhysQ4 = AmProtocol.lazyPhysSurfaceQ4(scaleQ4());
        long physSurfaceQ4 = Math.min(contentHQ4, sPhysQ4);
        int surfWPx = (sv.viewportWPx > 0) ? sv.viewportWPx : Math.max(1, sv.getWidth());
        int surfHPx = Math.max(0, q4ToPxLong(physSurfaceQ4));

        /* Sol H-5 + M-2 + H-6: Atomically install surface bounds, physical offset
         * (restoreScrollYQ4 - logicalBaseYQ4), scrollGen, and jumpSeq watermark under
         * callback suppression BEFORE row reprojection. */
        boolean zeroHeight = sv.viewportHQ4 == 0;
        boolean needsReposition = !sv.hasListWindow
            || sv.windowHadZeroHeight != zeroHeight
            || sv.logicalBaseYQ4 != logicalBaseYQ4
            || sv.scrollGen != scrollGen
            || !sv.hasJumpWatermark
            || jumpSeq > sv.lastJumpSeq;

        sv.suppressScrollCallback = true;
        try {
            sv.hasListWindow = true;
            sv.windowHadZeroHeight = zeroHeight;
            sv.listId = listId;
            sv.contentHQ4 = contentHQ4;
            sv.logicalBaseYQ4 = logicalBaseYQ4;
            sv.windowOriginYQ4 = windowOriginYQ4;
            sv.lastSurfaceHPx = surfHPx;
            sv.scrollGen = scrollGen;
            if (!sv.hasJumpWatermark || jumpSeq > sv.lastJumpSeq) {
                sv.lastJumpSeq = jumpSeq;
                sv.hasJumpWatermark = true;
            }
            sv.committedLogicalScrollYQ4 = restoreScrollYQ4;
            sv.surface.setSurfaceBounds(surfWPx, surfHPx, logicalBaseYQ4, windowOriginYQ4);
            if (needsReposition) {
                long physQ4 = zeroHeight ? 0L : Math.max(0L, restoreScrollYQ4 - logicalBaseYQ4);
                sv.cancelFlingAndScrollToPhysicalLocked(q4ToPxLong(physQ4));
            }
        } finally {
            sv.suppressScrollCallback = false;
        }
    }

    @Override
    public void scrollTo(long nodeId, long targetYQ4, long jumpSeq) {
        checkUiThread();
        NodeRecord rec = nodes.get(nodeId);
        AlienScrollView sv = (rec != null) ? rec.scrollView : null;
        if (sv == null) {
            return;
        }
        if (jumpSeq != 0L && sv.hasJumpWatermark && jumpSeq < sv.lastJumpSeq) {
            return;
        }
        if (jumpSeq != 0L) {
            sv.lastJumpSeq = jumpSeq;
            sv.hasJumpWatermark = true;
        }
        sv.committedLogicalScrollYQ4 = targetYQ4;
        long physQ4 = Math.max(0L, targetYQ4 - sv.logicalBaseYQ4);
        sv.scrollToPhysicalSuppressed(q4ToPxLong(physQ4));
    }

    @Override
    public void scrollRestore(long nodeId, long restoreYQ4, long jumpSeq) {
        checkUiThread();
        NodeRecord rec = nodes.get(nodeId);
        AlienScrollView sv = (rec != null) ? rec.scrollView : null;
        if (sv == null) {
            return;
        }
        sv.lastJumpSeq = jumpSeq;
        sv.hasJumpWatermark = true;
        sv.committedLogicalScrollYQ4 = restoreYQ4;
        long physQ4 = Math.max(0L, restoreYQ4 - sv.logicalBaseYQ4);
        sv.scrollToPhysicalSuppressed(q4ToPxLong(physQ4));
    }

    @Override
    public long getScrollBindIncarnation(long nodeId) {
        checkUiThread();
        NodeRecord rec = nodes.get(nodeId);
        return (rec != null && rec.scrollView != null) ? rec.scrollView.bindIncarnation : 0L;
    }

    @Override
    public void ackScroll(long nodeId, long scrollGen, long sampleSeq, long committedLogicalYQ4) {
        checkUiThread();
        NodeRecord rec = nodes.get(nodeId);
        AlienScrollView sv = (rec != null) ? rec.scrollView : null;
        if (sv != null && sv.scrollGen == scrollGen) {
            sv.hasPendingScroll = false;
            sv.committedLogicalScrollYQ4 = committedLogicalYQ4;
        }
    }

    /** Programmatically align mounted ScrollView with a logical offset under callback suppression. */
    public boolean syncScrollViewPosition(long nodeId, long logicalYQ4) {
        checkUiThread();
        NodeRecord rec = nodes.get(nodeId);
        AlienScrollView sv = (rec != null) ? rec.scrollView : null;
        if (sv == null) {
            return false;
        }
        long physQ4 = Math.max(0L, logicalYQ4 - sv.logicalBaseYQ4);
        sv.syncPhysicalSuppressed(q4ToPxLong(physQ4));
        return true;
    }

    @Override
    public void ackTextCommit(long nodeId, String committedText, long committedRev) {
        checkUiThread();
        NodeRecord rec = nodes.get(nodeId);
        TextFieldState st = (rec != null) ? rec.textField : null;
        if (st != null) {
            st.committedText = (committedText != null) ? committedText : "";
            if (committedRev > st.maxSeenRev) {
                st.maxSeenRev = committedRev;
            }
        }
    }

    @Override
    public void restoreCommittedText(long nodeId, String committedText) {
        checkUiThread();
        NodeRecord rec = nodes.get(nodeId);
        if (rec != null && rec.view instanceof EditText && rec.textField != null) {
            TextFieldState st = rec.textField;
            String target = (committedText != null) ? committedText : st.committedText;
            st.committedText = target;
            AndroidViewChromeStyle.applyEditTextValueSuppressed((EditText) rec.view, st, target);
        }
    }

    @Override
    public void restoreCommittedToggle(long nodeId, boolean committedChecked) {
        checkUiThread();
        NodeRecord rec = nodes.get(nodeId);
        if (rec != null && rec.view instanceof Switch && rec.toggle != null) {
            ToggleState ts = rec.toggle;
            ts.committedChecked = committedChecked;
            Switch sw = (Switch) rec.view;
            if (sw.isChecked() != committedChecked) {
                ts.suppressCallback = true;
                try {
                    sw.setChecked(committedChecked);
                } finally {
                    ts.suppressCallback = false;
                }
            }
        }
    }

    @Override
    public void restoreCommittedToggle(long nodeId) {
        checkUiThread();
        NodeRecord rec = nodes.get(nodeId);
        if (rec != null && rec.toggle != null) {
            restoreCommittedToggle(nodeId, rec.toggle.committedChecked);
        }
    }

    @Override
    public void restoreCommittedScroll(long nodeId, long committedLogicalScrollYQ4) {
        checkUiThread();
        NodeRecord rec = nodes.get(nodeId);
        AlienScrollView sv = (rec != null) ? rec.scrollView : null;
        if (sv != null) {
            sv.committedLogicalScrollYQ4 = committedLogicalScrollYQ4;
            long physQ4 = Math.max(0L, committedLogicalScrollYQ4 - sv.logicalBaseYQ4);
            sv.scrollToPhysicalSuppressed(q4ToPxLong(physQ4));
        }
    }

    private ThreadPoolExecutor ensureAssetDecodeExecutor() {
        synchronized (assetCacheLock) {
            if (backendDestroyed) return null;
            if (assetDecodeExecutor == null) {
                /* Unbounded visible-image decode pool: on-screen rows are never dropped
                 * by speculative prefetch traffic, and stale tasks exit immediately via
                 * volatile NodeRecord.imageRequestGen checks before reading disk. */
                ThreadPoolExecutor exec = new ThreadPoolExecutor(
                    2, 2, 15L, TimeUnit.SECONDS,
                    new LinkedBlockingQueue<Runnable>(),
                    new PrefetchThreadFactory());
                exec.allowCoreThreadTimeOut(true);
                assetDecodeExecutor = exec;
            }
            return assetDecodeExecutor;
        }
    }

    private ThreadPoolExecutor ensureAssetPrefetchExecutor() {
        synchronized (assetCacheLock) {
            if (backendDestroyed) return null;
            if (assetPrefetchExecutor == null) {
                ThreadPoolExecutor exec = new ThreadPoolExecutor(
                    2, 2, 15L, TimeUnit.SECONDS,
                    new LinkedBlockingQueue<Runnable>(32),
                    new PrefetchThreadFactory(),
                    new ThreadPoolExecutor.AbortPolicy());
                exec.allowCoreThreadTimeOut(true);
                assetPrefetchExecutor = exec;
            }
            return assetPrefetchExecutor;
        }
    }

    private Bitmap getCachedAssetBitmap(String assetId) {
        synchronized (assetCacheLock) {
            CachedBitmap entry = assetBitmapCache.get(assetId);
            if (entry != null && entry.bitmap != null && !entry.bitmap.isRecycled()) {
                return entry.bitmap;
            }
            if (entry != null) {
                assetBitmapCache.remove(assetId);
            }
            return null;
        }
    }

    private static final int ASSET_DEFAULT_BUCKET_PX = 1024;
    private static final int ASSET_MAX_BUCKET_PX = 2048;

    static int computeAssetBucketPxForLongPx(int longPx) {
        if (longPx <= 0) {
            return ASSET_DEFAULT_BUCKET_PX;
        }
        if (longPx >= ASSET_MAX_BUCKET_PX) {
            return ASSET_MAX_BUCKET_PX;
        }
        return ((longPx + 255) / 256) * 256;
    }

    private int computeAssetBucketPx(NodeRecord rec) {
        int longPx = Math.max(q4ToPx(rec.frameWQ4), q4ToPx(rec.frameHQ4));
        return computeAssetBucketPxForLongPx(longPx);
    }

    private static String assetCacheKey(String assetId, int bucketPx) {
        return assetId + "#" + bucketPx;
    }

    static int computeInSampleSize(int outW, int outH, int maxDimPx) {
        int sample = 1;
        if (maxDimPx <= 0 || outW <= 0 || outH <= 0) {
            return sample;
        }
        while (sample <= (Integer.MAX_VALUE / 2)
                && (outW / (sample * 2)) >= maxDimPx
                && (outH / (sample * 2)) >= maxDimPx) {
            sample *= 2;
        }
        return sample;
    }

    private Bitmap decodeAndCacheBundledAsset(String assetId, int bucketPx, NodeRecord rec, long reqGen) {
        final String cacheKey = assetCacheKey(assetId, bucketPx);
        boolean allNotFound = true;
        for (int i = 0; i < ASSET_EXTS.length; i++) {
            if (backendDestroyed || (rec != null && rec.imageRequestGen != reqGen)) return null;
            String ext = ASSET_EXTS[i];
            int sample = 1;
            try (InputStream probe = appContext.getAssets().open(assetId + ext)) {
                allNotFound = false;
                BitmapFactory.Options bounds = new BitmapFactory.Options();
                bounds.inJustDecodeBounds = true;
                BitmapFactory.decodeStream(probe, null, bounds);
                if (bounds.outWidth <= 0 || bounds.outHeight <= 0) {
                    continue;
                }
                sample = computeInSampleSize(bounds.outWidth, bounds.outHeight, bucketPx);
            } catch (FileNotFoundException ignored) {
                continue;
            } catch (IOException ignored) {
                allNotFound = false;
                continue;
            }
            if (backendDestroyed || (rec != null && rec.imageRequestGen != reqGen)) return null;
            try (InputStream is = appContext.getAssets().open(assetId + ext)) {
                allNotFound = false;
                BitmapFactory.Options opts = new BitmapFactory.Options();
                opts.inSampleSize = sample;
                /* Opaque JPEG photos decode ~2x faster and consume half the RAM in RGB_565. */
                if (i == 0) {
                    opts.inPreferredConfig = Bitmap.Config.RGB_565;
                }
                Bitmap bmp = BitmapFactory.decodeStream(is, null, opts);
                if (bmp != null) {
                    if (backendDestroyed || (rec != null && rec.imageRequestGen != reqGen)) {
                        bmp.recycle();
                        return null;
                    }
                    bmp.prepareToDraw();
                    synchronized (assetCacheLock) {
                        if (backendDestroyed) {
                            bmp.recycle();
                            return null;
                        }
                        CachedBitmap existing = assetBitmapCache.get(cacheKey);
                        if (existing != null && !existing.bitmap.isRecycled()) {
                            bmp.recycle();
                            return existing.bitmap;
                        }
                        assetBitmapCache.put(cacheKey, new CachedBitmap(bmp));
                        return bmp;
                    }
                }
            } catch (FileNotFoundException ignored) {
                /* try next extension */
            } catch (IOException ignored) {
                allNotFound = false;
            } catch (OutOfMemoryError oom) {
                /* Trim cached bitmaps on speculative lookahead or low-RAM decode OOM without crashing the app. */
                allNotFound = false;
                synchronized (assetCacheLock) {
                    assetBitmapCache.trimToSize(assetBitmapCache.maxSize() / 2);
                }
                return null;
            }
        }
        /* Only negative-cache definitive FileNotFound across all extensions (never transient I/O or OOM). */
        if (allNotFound) {
            synchronized (assetCacheLock) {
                if (!backendDestroyed && missingAssetCache.size() < ASSET_NEGATIVE_CACHE_CAP) {
                    missingAssetCache.put(assetId, Boolean.TRUE);
                }
            }
        }
        return null;
    }

    /** Asynchronously pre-decode and GPU-warm upcoming indexed sibling photos (e.g. photo_N+1..N+6). */
    private void prefetchSiblingAssets(String assetId, final int bucketPx) {
        if (backendDestroyed || assetId == null) return;
        int under = assetId.lastIndexOf('_');
        if (under <= 0 || under >= assetId.length() - 1) return;
        int baseIdx = 0;
        for (int i = under + 1; i < assetId.length(); i++) {
            char ch = assetId.charAt(i);
            if (ch < '0' || ch > '9') return;
            baseIdx = baseIdx * 10 + (ch - '0');
            if (baseIdx > 100000) return;
        }
        ThreadPoolExecutor exec = ensureAssetPrefetchExecutor();
        if (exec == null) return;
        String prefix = assetId.substring(0, under + 1);
        for (int delta = 1; delta <= ASSET_PREFETCH_LOOKAHEAD; delta++) {
            final String nextId = prefix + (baseIdx + delta);
            final String nextKey = assetCacheKey(nextId, bucketPx);
            if (getCachedAssetBitmap(nextKey) != null || missingAssetCache.containsKey(nextId)) {
                continue;
            }
            if (inFlightAssetPrefetch.putIfAbsent(nextKey, Boolean.TRUE) != null) {
                continue;
            }
            try {
                exec.execute(new Runnable() {
                    @Override
                    public void run() {
                        android.os.Process.setThreadPriority(android.os.Process.THREAD_PRIORITY_BACKGROUND);
                        try {
                            if (!backendDestroyed && getCachedAssetBitmap(nextKey) == null
                                    && !missingAssetCache.containsKey(nextId)) {
                                decodeAndCacheBundledAsset(nextId, bucketPx, null, 0L);
                            }
                        } finally {
                            inFlightAssetPrefetch.remove(nextKey);
                        }
                    }
                });
            } catch (RuntimeException rejected) {
                inFlightAssetPrefetch.remove(nextKey);
                return;
            }
        }
    }

    private void loadBundledAssetAsync(final long nodeId, final NodeRecord rec, final String assetId) {
        final long reqGen = imageLoader.nextRequestGen();
        rec.imageRequestGen = reqGen;
        if (assetId == null || assetId.isEmpty() || assetId.indexOf('/') >= 0
                || assetId.indexOf('\\') >= 0 || assetId.indexOf("..") >= 0) {
            rec.loadedAssetBucketPx = 0;
            rec.pendingAssetBucketPx = 0;
            rec.hasBundledAsset = false;
            rec.loadedAssetId = "";
            applyImagePlaceholderIfReady(rec);
            return;
        }
        final int bucketPx = computeAssetBucketPx(rec);
        final String cacheKey = assetCacheKey(assetId, bucketPx);
        Bitmap cached = getCachedAssetBitmap(cacheKey);
        if (cached != null) {
            rec.loadedAssetBucketPx = bucketPx;
            rec.pendingAssetBucketPx = 0;
            rec.hasBundledAsset = true;
            rec.loadedAssetId = assetId;
            AndroidViewTypes.setNodeImageBitmap(rec, cached);
            prefetchSiblingAssets(assetId, bucketPx);
            return;
        }
        if (missingAssetCache.containsKey(assetId)) {
            rec.loadedAssetBucketPx = 0;
            rec.pendingAssetBucketPx = 0;
            rec.hasBundledAsset = false;
            rec.loadedAssetId = "";
            applyImagePlaceholderIfReady(rec);
            return;
        }
        /* Keep the currently displayed lower-resolution bitmap on screen during a
         * frame-growth bucket upgrade (avoiding visible flicker on rotation/lightbox). */
        boolean preserveCurrent = (rec.loadedAssetBucketPx > 0 && assetId.equals(rec.loadedAssetId));
        rec.hasBundledAsset = true;
        if (!preserveCurrent) {
            rec.loadedAssetBucketPx = 0;
            rec.loadedAssetId = "";
            applyImagePlaceholderIfReady(rec);
        }
        ThreadPoolExecutor exec = ensureAssetDecodeExecutor();
        if (exec == null) {
            rec.pendingAssetBucketPx = 0;
            return;
        }
        rec.pendingAssetBucketPx = bucketPx;
        try {
            exec.execute(new Runnable() {
                @Override
                public void run() {
                    android.os.Process.setThreadPriority(android.os.Process.THREAD_PRIORITY_BACKGROUND);
                    if (backendDestroyed || rec.imageRequestGen != reqGen) return;
                    Bitmap ready = getCachedAssetBitmap(cacheKey);
                    if (ready == null) {
                        ready = decodeAndCacheBundledAsset(assetId, bucketPx, rec, reqGen);
                    }
                    if (backendDestroyed || rec.imageRequestGen != reqGen) return;
                    final Bitmap decoded = ready;
                    uiHandler.post(new Runnable() {
                        @Override
                        public void run() {
                            if (backendDestroyed) return;
                            NodeRecord cur = nodes.get(nodeId);
                            if (cur != rec || cur == null || cur.kind != AmProtocol.VIEW_IMAGE
                                    || cur.imageRequestGen != reqGen
                                    || !assetId.equals(cur.assetId)) {
                                return;
                            }
                            cur.pendingAssetBucketPx = 0;
                            if (decoded == null || decoded.isRecycled()) {
                                if (missingAssetCache.containsKey(assetId)) {
                                    cur.hasBundledAsset = false;
                                }
                                return;
                            }
                            cur.loadedAssetBucketPx = bucketPx;
                            cur.loadedAssetId = assetId;
                            AndroidViewTypes.setNodeImageBitmap(cur, decoded);
                            prefetchSiblingAssets(assetId, bucketPx);
                        }
                    });
                }
            });
        } catch (RuntimeException ignored) {
            /* Executor shutting down during backend destroy(). */
            rec.pendingAssetBucketPx = 0;
        }
    }

    private void destroyNativeHostedView(NodeRecord rec) {
        rec.mountGen = ++nextMountGen;
        rec.bindGen += 1L;
        if (rec.nativeHostedView != null) {
            AlienNativeRegistries.NativeViewFactory<View> f = nativeViewRegistry.get(rec.nativeKind);
            View hv = rec.nativeHostedView;
            rec.nativeHostedView = null;
            rec.nativeMounted = false;
            if (f != null) {
                try { f.destroy(hv); } catch (RuntimeException ignored) {}
            }
            if (rec.view instanceof ViewGroup) {
                ((ViewGroup) rec.view).removeView(hv);
            }
        }
    }

    private void mountNativeHostedViewIfReady(final long id, final NodeRecord rec) {
        if (rec.kind != AmProtocol.VIEW_NATIVE || rec.nativeMounted || rec.nativeKind == null) {
            return;
        }
        rec.nativeMounted = true;
        final AlienNativeRegistries.NativeViewFactory<View> f = nativeViewRegistry.get(rec.nativeKind);
        if (f == null) return; /* Unregistered kind mounts inert empty FrameLayout placeholder. */
        final long capturedMountGen = rec.mountGen;
        AlienNativeRegistries.NativeEventEmitter emitter = new AlienNativeRegistries.NativeEventEmitter() {
            @Override
            public void emit(int eventCode, long arg1U, int arg2, String payload) {
                NodeRecord cur = nodes.get(id);
                if (cur == null || cur.mountGen != capturedMountGen) return;
                if (nativeEventListener != null && cur.dismissHandlerId != 0L) {
                    long ep = (liveViewEpoch != 0L) ? liveViewEpoch : cur.dismissViewEpoch;
                    nativeEventListener.onNativeEvent(id, cur.dismissHandlerId, eventCode,
                        (int) arg1U, arg2, (payload != null) ? payload : "", ep);
                }
            }
        };
        try {
            View hv = f.create(rec.nativeKind, rec.nativeConfig, emitter);
            if (hv != null && rec.view instanceof ViewGroup) {
                ((ViewGroup) rec.view).addView(hv, new FrameLayout.LayoutParams(
                    ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
                rec.nativeHostedView = hv;
            }
        } catch (RuntimeException ignored) {
            destroyNativeHostedView(rec);
        }
    }

    @Override
    public void setPropInt(long id, int propId, int value) {
        checkUiThread();
        NodeRecord rec = nodes.get(id);
        if (rec == null) {
            return;
        }
        View v = rec.view;
        switch (propId) {
            case AmProtocol.PROP_BG_RGBA: {
                int bgArgb = AndroidViewTypes.rgbaToArgb(value);
                rec.appHasBgColor = true;
                rec.appBgColor = bgArgb;
                if ("chrome:root".equals(rec.chromeRole)) {
                    boolean unchanged = rec.hasBgColor && rec.bgColor == bgArgb;
                    rec.hasBgColor = true;
                    rec.bgColor = bgArgb;
                    syncSystemBarsForTheme(AndroidViewTypes.argbIsDark(bgArgb));
                    if (!unchanged) {
                        markBackgroundDirty(id, rec);
                    }
                    break;
                }
                if (!AndroidViewTypes.chromeOwnsBackground(rec.chromeRole)) {
                    boolean unchanged = rec.hasBgColor && rec.bgColor == bgArgb;
                    rec.hasBgColor = true;
                    rec.bgColor = bgArgb;
                    if (!unchanged) {
                        markBackgroundDirty(id, rec);
                    }
                }
                break;
            }
            case AmProtocol.PROP_FG_RGBA: {
                int fgArgb = AndroidViewTypes.rgbaToArgb(value);
                rec.hasFgColor = true;
                rec.fgColorArgb = fgArgb;
                if (v instanceof PooledTextView) {
                    /* PooledTextView.applyColor deduplicates against its live color (updated by tintM3Children). */
                    ((PooledTextView) v).applyColor(rec.fgColorArgb);
                } else if (v instanceof PooledButton) {
                    ((PooledButton) v).applyColor(rec.fgColorArgb);
                } else if (v instanceof TextView) {
                    /* Skip only when the live list is already this single color: a stateful theme list whose
                     * current color happens to match must still be replaced, or disabled/pressed states keep it. */
                    ColorStateList cur = ((TextView) v).getTextColors();
                    if (cur == null || cur.isStateful() || cur.getDefaultColor() != rec.fgColorArgb) {
                        ((TextView) v).setTextColor(rec.fgColorArgb);
                    }
                } else if (v instanceof ImageView && rec.isIcon) {
                    ImageView iv = (ImageView) v;
                    boolean hadFilter = (iv.getColorFilter() != null);
                    if (hadFilter) iv.clearColorFilter();
                    ColorStateList curTint = iv.getImageTintList();
                    if (hadFilter || curTint == null || curTint.isStateful()
                            || curTint.getDefaultColor() != rec.fgColorArgb) {
                        AndroidViewTypes.setNodeImageTint(rec, ColorStateList.valueOf(rec.fgColorArgb));
                    }
                }
                if (!tintedChromeNodes.isEmpty()
                        && (AndroidViewTypes.isTintedChromeRole(rec.chromeRole)
                            || hasTintedChromeAncestor(v))) {
                    chromeDirty = true;
                }
                break;
            }
            case AmProtocol.PROP_FONT_SIZE_Q4:
                if (v instanceof PooledTextView) {
                    ((PooledTextView) v).applySize(value, scaledDensity);
                } else if (v instanceof PooledButton) {
                    ((PooledButton) v).applySize(value, scaledDensity);
                } else if (v instanceof TextView) {
                    ((TextView) v).setTextSize(TypedValue.COMPLEX_UNIT_PX, fontQ4ToPx(value));
                }
                break;
            case AmProtocol.PROP_FONT_WEIGHT: {
                int style = value >= 600 ? Typeface.BOLD : Typeface.NORMAL;
                if (v instanceof PooledTextView) {
                    ((PooledTextView) v).applyWeight(style);
                } else if (v instanceof PooledButton) {
                    ((PooledButton) v).applyWeight(style);
                } else if (v instanceof TextView) {
                    ((TextView) v).setTypeface(null, style);
                }
                break;
            }
            case AmProtocol.PROP_RADIUS_Q4: {
                float rPx = (float) q4ToPx(value);
                rec.appHasRadius = true;
                rec.appRadiusPx = rPx;
                if (!AndroidViewChromeStyle.chromeOwnsRadius(rec.chromeRole)) {
                    if (rec.hasRadius && rec.radiusPx == rPx) break;
                    rec.hasRadius = true;
                    rec.radiusPx = rPx;
                    markBackgroundDirty(id, rec);
                }
                break;
            }
            case AmProtocol.PROP_BORDER_W_Q4: {
                int bwPx = q4ToPx(value);
                rec.appHasBorderWidth = true;
                rec.appBorderWidthPx = bwPx;
                if (!AndroidViewChromeStyle.chromeOwnsBorder(rec.chromeRole)) {
                    if (rec.hasBorderWidth && rec.borderWidthPx == bwPx) break;
                    rec.hasBorderWidth = true;
                    rec.borderWidthPx = bwPx;
                    markBackgroundDirty(id, rec);
                }
                break;
            }
            case AmProtocol.PROP_BORDER_RGBA: {
                int bdArgb = AndroidViewTypes.rgbaToArgb(value);
                rec.appHasBorderColor = true;
                rec.appBorderColor = bdArgb;
                if (!AndroidViewChromeStyle.chromeOwnsBorder(rec.chromeRole)) {
                    if (rec.hasBorderColor && rec.borderColor == bdArgb) break;
                    rec.hasBorderColor = true;
                    rec.borderColor = bdArgb;
                    markBackgroundDirty(id, rec);
                }
                break;
            }
            case AmProtocol.PROP_OPACITY_Q8: {
                final float targetA = Math.max(0f, Math.min(1f, value / 255.0f));
                if (rec.alphaEndAction == null && v.getAlpha() == targetA) {
                    rec.setDirty(AndroidViewTypes.DIRTY_ALPHA, targetA != 1f);
                    break;
                }
                int durMs = rec.animDurationMs;
                if (durMs > 150 && !ValueAnimator.areAnimatorsEnabled()) durMs = 150;
                if (!rec.hasInitialFrame || durMs <= 0) {
                    AndroidViewChromeStyle.cancelAlphaAnimation(rec);
                    if (targetA != 1f || (rec.dirtyFlags & AndroidViewTypes.DIRTY_ALPHA) != 0) v.setAlpha(targetA);
                    rec.setDirty(AndroidViewTypes.DIRTY_ALPHA, targetA != 1f);
                } else if (rec.alphaEndAction != null || targetA != 1f
                        || (rec.dirtyFlags & AndroidViewTypes.DIRTY_ALPHA) != 0) {
                    rec.dirtyFlags |= AndroidViewTypes.DIRTY_ALPHA;
                    Runnable endAction = new Runnable() {
                        @Override
                        public void run() {
                            if (rec.alphaEndAction != this) return;
                            rec.alphaEndAction = null;
                            rec.setDirty(AndroidViewTypes.DIRTY_ALPHA, targetA != 1f);
                        }
                    };
                    rec.alphaEndAction = endAction;
                    v.animate().alpha(targetA).setDuration(durMs).withEndAction(endAction).start();
                }
                break;
            }
            case AmProtocol.PROP_Z_INDEX:
                rec.hasAppZIndex = true;
                rec.appZIndex = value;
                if (v.getZ() != (float) value) v.setZ(value);
                AndroidViewChromeStyle.updateZDirty(rec);
                break;
            case AmProtocol.PROP_CHECKED:
                if (v instanceof Switch) {
                    ToggleState ts = rec.toggle;
                    if (ts != null) {
                        ts.committedChecked = (value != 0);
                        ts.suppressCallback = true;
                    }
                    try {
                        ((Switch) v).setChecked(value != 0);
                    } finally {
                        if (ts != null) ts.suppressCallback = false;
                    }
                }
                break;
            case AmProtocol.PROP_ENABLED:
                rec.enabled = (value != 0);
                if (rec.textField != null) {
                    rec.textField.propEnabled = (value != 0);
                    v.setEnabled(rec.textField.propEnabled && rec.textField.changeHandlerId != 0L);
                } else {
                    v.setEnabled(value != 0);
                    rec.setDirty(AndroidViewTypes.DIRTY_ENABLED, value == 0);
                    if (rec.scrollView != null) {
                        rec.scrollView.setEnabled(value != 0);
                    }
                }
                AndroidViewChromeStyle.applyWave3Accessibility(profile, rec);
                break;
            case AmProtocol.PROP_CLIP:
                if (rec.scrollView != null) {
                    /* AlienScrollView always clips its scrolled viewport to its own bounds. */
                    rec.scrollView.setClipChildren(true);
                    rec.scrollView.setClipToPadding(true);
                    rec.scrollView.setOutlineProvider(ViewOutlineProvider.BOUNDS);
                    rec.scrollView.setClipToOutline(true);
                    rec.scrollView.surface.setClipChildren(true);
                    rec.scrollView.surface.setClipToPadding(true);
                } else if (v instanceof ViewGroup) {
                    boolean clip = (value != 0);
                    ((ViewGroup) v).setClipChildren(clip);
                    ((ViewGroup) v).setClipToPadding(clip);
                    rec.setDirty(AndroidViewTypes.DIRTY_GROUP_CLIP, clip);
                    if (!(rec.hasRadius && rec.radiusPx > 0f && AndroidViewChromeStyle.usesRoundedClip(rec))
                            && rec.appliedClipRadius <= 0f) {
                        if (clip) {
                            v.setOutlineProvider(ViewOutlineProvider.BOUNDS);
                            v.setClipToOutline(true);
                            rec.dirtyFlags |= AndroidViewTypes.DIRTY_OUTLINE;
                        } else if ((rec.dirtyFlags & AndroidViewTypes.DIRTY_OUTLINE) != 0) {
                            // Disabling clipping leaves the outline in place for shadows until recycle.
                            v.setClipToOutline(false);
                        }
                    }
                }
                break;
            case AmProtocol.PROP_TEXT_REV: {
                if (rec.textField != null && v instanceof EditText) {
                    /* Sol H-7: stage pendingRev and flush once paired with pendingText. */
                    rec.textField.pendingRev = value & 0xFFFFFFFFL;
                    rec.textField.hasPendingRev = true;
                    AndroidViewChromeStyle.flushPendingTextPair((EditText) v, rec.textField);
                }
                break;
            }
            case AmProtocol.PROP_MAX_LINES: {
                int lines = value == 0 ? Integer.MAX_VALUE : value;
                if (v instanceof PooledTextView) {
                    ((PooledTextView) v).applyMaxLines(lines);
                } else if (v instanceof PooledButton) {
                    ((PooledButton) v).applyMaxLines(lines);
                } else if (v instanceof TextView) {
                    ((TextView) v).setMaxLines(lines);
                }
                break;
            }
            case AmProtocol.PROP_TEXT_ALIGN: {
                int g = (value == 1) ? Gravity.CENTER : ((value == 2) ? Gravity.END : Gravity.START);
                g |= Gravity.CENTER_VERTICAL;
                if (v instanceof PooledTextView) {
                    ((PooledTextView) v).applyGravity(g);
                } else if (v instanceof PooledButton) {
                    ((PooledButton) v).applyGravity(g);
                } else if (v instanceof TextView) {
                    ((TextView) v).setGravity(g);
                }
                break;
            }
            case AmProtocol.PROP_SCROLL_CONTENT_H: {
                AlienScrollView sv = rec.scrollView;
                if (sv != null && !sv.isLazyList) {
                    sv.contentHQ4 = value;
                    int wPx = (sv.viewportWPx > 0) ? sv.viewportWPx : Math.max(1, sv.getWidth());
                    sv.surface.setSurfaceBounds(wPx, q4ToPx(value), 0L, 0L);
                }
                break;
            }
            case AmProtocol.PROP_IMAGE_FIT:
                rec.imageFit = value;
                rec.hasImageFit = true;
                if (v instanceof ImageView && !rec.isIcon) {
                    ImageView iv = (ImageView) v;
                    if (value == AmProtocol.IMAGE_FIT_COVER) {
                        iv.setScaleType(ImageView.ScaleType.CENTER_CROP);
                    } else if (value == AmProtocol.IMAGE_FIT_STRETCH) {
                        iv.setScaleType(ImageView.ScaleType.FIT_XY);
                    } else {
                        iv.setScaleType(ImageView.ScaleType.FIT_CENTER);
                    }
                }
                break;
            case AmProtocol.PROP_IMAGE_ASPECT_Q4:
                rec.imageAspectQ4 = value;
                break;
            case AmProtocol.PROP_REFRESHING:
                rec.refreshing = (value != 0);
                AndroidViewChromeStyle.updateRefreshSpinner(context, rec, q4ToPx(24 * 16));
                break;
            case AmProtocol.PROP_NAV_TRANSITION:
                rec.navTransition = value;
                rec.hasNavTransition = true;
                break;
            case AmProtocol.PROP_A11Y_TRAITS:
                rec.a11yTraits = value;
                AndroidViewChromeStyle.applyWave3Accessibility(profile, rec);
                break;
            case AmProtocol.PROP_SCALE_Q8:
                rec.scaleQ8 = value;
                AndroidViewChromeStyle.applyCompositorTransform(rec, density);
                break;
            case AmProtocol.PROP_TRANSLATE_X_Q4:
                rec.translateXQ4 = value;
                AndroidViewChromeStyle.applyCompositorTransform(rec, density);
                break;
            case AmProtocol.PROP_TRANSLATE_Y_Q4:
                rec.translateYQ4 = value;
                AndroidViewChromeStyle.applyCompositorTransform(rec, density);
                break;
            case AmProtocol.PROP_ROTATE_Q4:
                rec.rotateQ4 = value;
                AndroidViewChromeStyle.applyCompositorTransform(rec, density);
                break;
            case AmProtocol.PROP_ANIM_DURATION_MS:
                rec.animDurationMs = value;
                break;
            case AmProtocol.PROP_ANIM_CURVE:
                rec.animCurve = value;
                break;
            case AmProtocol.PROP_SHEET_DETENT:
                rec.sheetDetent = value;
                break;
            case AmProtocol.PROP_INPUT_TYPE:
                if (v instanceof EditText) {
                    EditText et = (EditText) v;
                    int multi = et.getInputType() & InputType.TYPE_TEXT_FLAG_MULTI_LINE;
                    int it = (value == AmProtocol.INPUT_EMAIL)
                        ? (InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_VARIATION_EMAIL_ADDRESS)
                        : (value == AmProtocol.INPUT_NUMBER)
                            ? InputType.TYPE_CLASS_NUMBER
                            : (value == AmProtocol.INPUT_PASSWORD)
                                ? (InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_VARIATION_PASSWORD)
                                : (InputType.TYPE_CLASS_TEXT | multi);
                    if (et.getInputType() != it) {
                        int s0 = et.getSelectionStart(), s1 = et.getSelectionEnd();
                        TextFieldState st = rec.textField;
                        boolean prevSup = st != null && st.suppressCallback;
                        if (st != null) st.suppressCallback = true;
                        try { et.setInputType(it); } finally { if (st != null) st.suppressCallback = prevSup; }
                        int n = et.getText().length();
                        if (s0 >= 0 && s1 >= 0) et.setSelection(Math.min(s0, n), Math.min(s1, n));
                    }
                }
                break;
            case AmProtocol.PROP_RETURN_KEY:
                if (v instanceof EditText) {
                    int ime = (value == AmProtocol.RETURN_DONE) ? EditorInfo.IME_ACTION_DONE
                            : (value == AmProtocol.RETURN_NEXT) ? EditorInfo.IME_ACTION_NEXT
                            : (value == AmProtocol.RETURN_SEARCH) ? EditorInfo.IME_ACTION_SEARCH
                            : (value == AmProtocol.RETURN_SEND) ? EditorInfo.IME_ACTION_SEND
                            : EditorInfo.IME_ACTION_UNSPECIFIED;
                    ((EditText) v).setImeOptions(ime);
                }
                break;
            case AmProtocol.PROP_FOCUSED:
                if (v instanceof EditText) {
                    final TextFieldState st = rec.textField;
                    if (st != null) st.desiredFocused = (value != 0);
                    if (value != 0) {
                        if (v.isAttachedToWindow()) {
                            if (!v.isFocused()) v.requestFocus();
                        } else {
                            v.post(() -> { if ((st == null || st.desiredFocused) && v.isAttachedToWindow() && !v.isFocused()) v.requestFocus(); });
                        }
                    } else if (v.isFocused()) {
                        v.clearFocus();
                    }
                }
                break;
            default:
                break;
        }
    }

    @Override
    public void setPropString(long id, int propId, String value) {
        checkUiThread();
        NodeRecord rec = nodes.get(id);
        if (rec == null) {
            return;
        }
        View v = rec.view;
        String text = (value != null) ? value : "";
        switch (propId) {
            case AmProtocol.PROP_TEXT:
                if (v instanceof EditText) {
                    EditText et = (EditText) v;
                    if (rec.textField != null) {
                        /* Sol H-7: stage pendingText and flush once paired with pendingRev. */
                        rec.textField.pendingText = text;
                        rec.textField.hasPendingText = true;
                        AndroidViewChromeStyle.flushPendingTextPair(et, rec.textField);
                    } else {
                        et.setText(text);
                    }
                } else if (v instanceof PooledTextView) {
                    ((PooledTextView) v).applyText(text);
                } else if (v instanceof PooledButton) {
                    ((PooledButton) v).applyText(text);
                } else if (v instanceof TextView) {
                    TextView tv = (TextView) v;
                    CharSequence cur = tv.getText();
                    if (cur == null || (cur instanceof android.text.Spanned)
                            || cur.length() != text.length() || !text.contentEquals(cur)) {
                        tv.setText(text);
                    }
                }
                break;
            case AmProtocol.PROP_PLACEHOLDER:
                if (v instanceof EditText) {
                    ((EditText) v).setHint(text);
                }
                break;
            case AmProtocol.PROP_ASSET_ID:
                rec.assetId = text;
                if (v instanceof ImageView && text.startsWith("icon:")) {
                    ImageView iv = (ImageView) v;
                    pendingAssetNodes.remove(id);
                    rec.imageRequestGen = imageLoader.nextRequestGen();
                    rec.loadedAssetBucketPx = 0;
                    rec.pendingAssetBucketPx = 0;
                    rec.hasBundledAsset = false;
                    rec.loadedAssetId = "";
                    rec.isIcon = true;
                    int resId = resolveIconDrawableId(text);
                    iv.setScaleType(ImageView.ScaleType.FIT_CENTER);
                    if (resId != 0) {
                        AndroidViewTypes.setNodeImageResource(rec, resId);
                    }
                    if (rec.hasFgColor) {
                        AndroidViewTypes.setNodeImageTint(rec, ColorStateList.valueOf(rec.fgColorArgb));
                    }
                    if (!tintedChromeNodes.isEmpty()
                            && (AndroidViewTypes.isTintedChromeRole(rec.chromeRole)
                                || hasTintedChromeAncestor(v))) {
                        chromeDirty = true;
                    }
                } else if (profile == AmProtocol.PROFILE_WAVE3_V1 && rec.kind == AmProtocol.VIEW_IMAGE) {
                    pendingAssetNodes.remove(id);
                    rec.pendingAssetBucketPx = 0;
                    rec.hasBundledAsset = false;
                    rec.isIcon = false;
                    AndroidViewTypes.setNodeImageTint(rec, null);
                    stageNodeImageCandidate(rec);
                } else if (v instanceof ImageView) {
                    ImageView iv = (ImageView) v;
                    rec.isIcon = false;
                    AndroidViewTypes.setNodeImageTint(rec, null);
                    if (!rec.hasImageFit) {
                        iv.setScaleType(ImageView.ScaleType.CENTER_CROP);
                    }
                    if (text.isEmpty()) {
                        pendingAssetNodes.remove(id);
                        rec.imageRequestGen = imageLoader.nextRequestGen();
                        rec.loadedAssetBucketPx = 0;
                        rec.pendingAssetBucketPx = 0;
                        rec.hasBundledAsset = false;
                        rec.loadedAssetId = "";
                        AndroidViewTypes.clearNodeImage(rec);
                    } else {
                        /* Preserve deterministic drawable-resource-first precedence; drawableIdCache
                         * caches misses as 0 in O(1) (1024 entries), avoiding repeated JNI scans. */
                        int resId = resolveDrawableId(text);
                        if (resId != 0) {
                            pendingAssetNodes.remove(id);
                            rec.imageRequestGen = imageLoader.nextRequestGen();
                            rec.loadedAssetBucketPx = 0;
                            rec.pendingAssetBucketPx = 0;
                            rec.hasBundledAsset = false;
                            rec.loadedAssetId = "";
                            AndroidViewTypes.setNodeImageResource(rec, resId);
                        } else if (applyBatchDepth > 0) {
                            /* Defer until endApplyBatch() so OP_SET_FRAME populates true view bounds
                             * before computeAssetBucketPx() chooses the downsampling bucket. */
                            rec.imageRequestGen = imageLoader.nextRequestGen();
                            rec.pendingAssetBucketPx = 0;
                            rec.hasBundledAsset = true;
                            if (!text.equals(rec.loadedAssetId)) {
                                rec.loadedAssetBucketPx = 0;
                                rec.loadedAssetId = "";
                            }
                            pendingAssetNodes.add(id);
                        } else {
                            loadBundledAssetAsync(id, rec, text);
                        }
                    }
                    if (applyBatchDepth > 0) {
                        markBackgroundDirty(id, rec);
                    } else {
                        AndroidViewChromeStyle.applyRoundedClip(rec, viewPool);
                    }
                }
                break;
            case AmProtocol.PROP_IMAGE_URI:
                rec.imageUri = text;
                stageNodeImageCandidate(rec);
                break;
            case AmProtocol.PROP_IMAGE_PLACEHOLDER:
                rec.imagePlaceholder = text;
                if (rec.committedImageKey == null && !rec.isIcon
                        && (rec.loadedAssetId == null || rec.loadedAssetId.isEmpty())) {
                    applyImagePlaceholderIfReady(rec);
                }
                break;
            case AmProtocol.PROP_A11Y_LABEL:
                rec.a11yLabel = text;
                if (profile == AmProtocol.PROFILE_WAVE3_V1) {
                    AndroidViewChromeStyle.applyWave3Accessibility(profile, rec);
                } else {
                    AndroidViewTypes.semanticView(rec).setContentDescription(text);
                    rec.dirtyFlags |= AndroidViewTypes.DIRTY_DESCRIPTION;
                }
                break;
            case AmProtocol.PROP_A11Y_ROLE:
                rec.a11yRole = text;
                if (text.startsWith("chrome:")) {
                    applyChromeRole(id, rec, text);
                } else {
                    String oldRole = rec.chromeRole;
                    boolean wasChrome = (oldRole != null && !oldRole.isEmpty());
                    rec.chromeRole = null;
                    tintedChromeNodes.remove(id);
                    if (AndroidViewTypes.isTintedChromeRole(oldRole)) {
                        AndroidViewChromeStyle.clearM3ChildTints(rec.view, nodes);
                        if (!tintedChromeNodes.isEmpty()) {
                            chromeDirty = true;
                        }
                    }
                    if (wasChrome) {
                        AndroidViewChromeStyle.restoreAppChromeProps(rec, oldRole);
                        markBackgroundDirty(id, rec);
                    }
                    if (profile == AmProtocol.PROFILE_WAVE3_V1) {
                        AndroidViewChromeStyle.applyWave3Accessibility(profile, rec);
                    } else if (("progress".equalsIgnoreCase(text) || "progressbar".equalsIgnoreCase(text))
                            && v instanceof AlienLayoutViewGroup) {
                        AlienLayoutViewGroup box = (AlienLayoutViewGroup) v;
                        if (box.getChildCount() == 0) {
                            ProgressBar pb = new ProgressBar(context, null, android.R.attr.progressBarStyleHorizontal);
                            pb.setIndeterminate(true);
                            box.addView(pb, new ViewGroup.LayoutParams(
                                ViewGroup.LayoutParams.MATCH_PARENT,
                                ViewGroup.LayoutParams.MATCH_PARENT));
                            rec.hasSyntheticChild = true;
                        }
                    }
                }
                break;
            case AmProtocol.PROP_TEST_ID:
                AndroidViewTypes.semanticView(rec).setTag(text);
                rec.dirtyFlags |= AndroidViewTypes.DIRTY_TAG;
                break;
            case AmProtocol.PROP_NATIVE_KIND:
                if (rec.kind == AmProtocol.VIEW_NATIVE) {
                    rec.nativeKind = text;
                    rec.mountGen = ++nextMountGen;
                    mountNativeHostedViewIfReady(id, rec);
                }
                break;
            case AmProtocol.PROP_NATIVE_CONFIG:
                if (rec.kind == AmProtocol.VIEW_NATIVE) {
                    rec.nativeConfig = text;
                    if (rec.nativeMounted && rec.nativeHostedView != null) {
                        AlienNativeRegistries.NativeViewFactory<View> f = nativeViewRegistry.get(rec.nativeKind);
                        if (f != null) {
                            try { f.updateConfig(rec.nativeHostedView, text); }
                            catch (RuntimeException ignored) { destroyNativeHostedView(rec); }
                        }
                    }
                }
                break;
            default:
                break;
        }
    }

    @Override
    public void unsetProp(long id, int propId) {
        checkUiThread();
        NodeRecord rec = nodes.get(id);
        if (rec == null) {
            return;
        }
        if (propId == AmProtocol.PROP_BG_RGBA) {
            rec.appHasBgColor = false;
            if (!AndroidViewTypes.chromeOwnsBackground(rec.chromeRole)) {
                rec.hasBgColor = false;
                markBackgroundDirty(id, rec);
            }
        } else if (propId == AmProtocol.PROP_BORDER_W_Q4) {
            rec.appHasBorderWidth = false;
            if (!AndroidViewChromeStyle.chromeOwnsBorder(rec.chromeRole)) {
                rec.hasBorderWidth = false;
                markBackgroundDirty(id, rec);
            }
        } else if (propId == AmProtocol.PROP_BORDER_RGBA) {
            rec.appHasBorderColor = false;
            if (!AndroidViewChromeStyle.chromeOwnsBorder(rec.chromeRole)) {
                rec.hasBorderColor = false;
                markBackgroundDirty(id, rec);
            }
        } else if (propId == AmProtocol.PROP_RADIUS_Q4) {
            rec.appHasRadius = false;
            if (!AndroidViewChromeStyle.chromeOwnsRadius(rec.chromeRole)) {
                rec.hasRadius = false;
                markBackgroundDirty(id, rec);
            }
        } else if (propId == AmProtocol.PROP_Z_INDEX) {
            rec.hasAppZIndex = false;
            rec.appZIndex = 0;
            View v = rec.view;
            PooledButton pb = (v instanceof PooledButton) ? (PooledButton) v : null;
            v.setTranslationZ(pb != null ? pb.defaultTranslationZ : 0f);
            if (!AndroidViewChromeStyle.chromeOwnsElevation(rec.chromeRole)) {
                v.setElevation(pb != null ? pb.defaultElevation : 0f);
            }
            AndroidViewChromeStyle.updateZDirty(rec);
        } else if (propId == AmProtocol.PROP_NAV_TRANSITION) {
            rec.navTransition = AmProtocol.NAV_TRANSITION_NONE;
            rec.hasNavTransition = false;
        } else if (AmProtocol.isProfileI32Prop(profile, propId)) {
            setPropInt(id, propId, AmProtocol.i32PropDefault(propId));
        } else if (propId == AmProtocol.PROP_TEXT || propId == AmProtocol.PROP_PLACEHOLDER
                || propId == AmProtocol.PROP_A11Y_LABEL || propId == AmProtocol.PROP_A11Y_ROLE
                || propId == AmProtocol.PROP_ASSET_ID || propId == AmProtocol.PROP_IMAGE_URI
                || propId == AmProtocol.PROP_IMAGE_PLACEHOLDER) {
            setPropString(id, propId, "");
        } else if (propId == AmProtocol.PROP_TEST_ID && (rec.dirtyFlags & AndroidViewTypes.DIRTY_TAG) != 0) {
            AndroidViewTypes.semanticView(rec).setTag(null);
            rec.dirtyFlags &= ~AndroidViewTypes.DIRTY_TAG;
        }
    }

    @Override
    public void bindEvent(final long id, int eventKind, final long handlerId, final long viewEpoch) {
        checkUiThread();
        NodeRecord rec = nodes.get(id);
        if (rec == null) {
            return;
        }
        View v = rec.view;
        switch (eventKind) {
            case AmProtocol.EV_TAP: {
                View tapTarget = AndroidViewTypes.semanticView(rec);
                rec.hasBoundTap = (handlerId != 0L);
                if (handlerId != 0L) {
                    final long boundIncarnation = rec.incarnation;
                    final View boundView = rec.view;
                    tapTarget.setOnClickListener(new View.OnClickListener() {
                        @Override
                        public void onClick(View view) {
                            if (tapListener != null) {
                                tapListener.onTap(id, handlerId, viewEpoch);
                            }
                            NodeRecord cur = nodes.get(id);
                            if (cur == rec && cur.incarnation == boundIncarnation
                                    && cur.view == boundView
                                    && ValueAnimator.areAnimatorsEnabled()
                                    && cur.scaleQ8 == 256 && cur.translateXQ4 == 0
                                    && cur.translateYQ4 == 0 && cur.rotateQ4 == 0
                                    && cur.transformAnimator == null
                                    && (cur.kind == AmProtocol.VIEW_BUTTON
                                        || cur.kind == AmProtocol.VIEW_IMAGE
                                        || "chrome:action_btn".equals(cur.chromeRole)
                                        || "chrome:fab".equals(cur.chromeRole)
                                        || "chrome:chip".equals(cur.chromeRole)
                                        || "chrome:chip_active".equals(cur.chromeRole)
                                        || "chrome:tab_active".equals(cur.chromeRole))) {
                                AndroidViewChromeStyle.startFeedbackScale(cur, 0.94f, 180L);
                            }
                        }
                    });
                } else {
                    tapTarget.setOnClickListener(null);
                    tapTarget.setClickable(false);
                }
                rec.setDirty(AndroidViewTypes.DIRTY_TAP, handlerId != 0L
                    || (tapTarget instanceof PooledButton && ((PooledButton) tapTarget).defaultClickable));
                if (rec.textField != null) {
                    rec.textField.submitHandlerId = handlerId;
                    rec.textField.submitViewEpoch = viewEpoch;
                }
                AndroidViewChromeStyle.applyWave3Accessibility(profile, rec);
                break;
            }
            case AmProtocol.EV_LONG_PRESS:
                rec.longPressHandlerId = handlerId;
                rec.longPressViewEpoch = viewEpoch;
                AndroidViewChromeStyle.updateWave3GestureTouchListener(id, rec, gestureHost);
                break;
            case AmProtocol.EV_SWIPE:
                rec.swipeHandlerId = handlerId;
                rec.swipeViewEpoch = viewEpoch;
                AndroidViewChromeStyle.updateWave3GestureTouchListener(id, rec, gestureHost);
                break;
            case AmProtocol.EV_REFRESH:
                rec.refreshHandlerId = handlerId;
                rec.refreshViewEpoch = viewEpoch;
                AndroidViewChromeStyle.updateWave3GestureTouchListener(id, rec, gestureHost);
                break;
            case AmProtocol.EV_SCROLL: {
                AlienScrollView sv = rec.scrollView;
                if (sv != null) {
                    sv.scrollHandlerId = handlerId;
                    sv.scrollViewEpoch = viewEpoch;
                    sv.bindIncarnation = ++nextScrollBindIncarnation;
                }
                break;
            }
            case AmProtocol.EV_TEXT_CHANGE: {
                TextFieldState st = rec.textField;
                if (st != null) {
                    st.changeHandlerId = handlerId;
                    st.viewEpoch = viewEpoch;
                    if (v instanceof EditText) {
                        v.setEnabled(st.propEnabled && handlerId != 0L);
                    }
                }
                break;
            }
            case AmProtocol.EV_TOGGLE: {
                rec.hasBoundToggle = (handlerId != 0L);
                ToggleState ts = rec.toggle;
                if (ts != null) {
                    ts.handlerId = handlerId;
                    ts.viewEpoch = viewEpoch;
                }
                AndroidViewChromeStyle.applyWave3Accessibility(profile, rec);
                break;
            }
            case AmProtocol.EV_DISMISS_MODAL:
                rec.dismissHandlerId = handlerId;
                rec.dismissViewEpoch = (handlerId != 0L) ? viewEpoch : 1L;
                break;
            default:
                break;
        }
    }

    /**
     * Measures text using Android StaticLayout + TextPaint metrics scaled by
     * Configuration.fontScale / scaledDensity matching TextView/Button rendering.
     * Reports non-negative width and height in q4 dp clamped to AM_Q4_COORD_MAX.
     */
    @Override
    public MeasuredSize measureText(int fontId, int fontWeight, int fontSizeQ4,
                                    int maxWidthQ4, int maxLines, String text) {
        checkUiThread();
        int fs = (fontSizeQ4 > 0) ? fontSizeQ4 : DEFAULT_FONT_SIZE_Q4;
        boolean bold = (fontWeight >= 600);
        String s = (text != null) ? text : "";
        int sizeAndWeight = (fs << 1) | (bold ? 1 : 0);
        boolean cacheable = s.length() <= 160 && fs < (1 << 30);
        int hash = 0;
        if (cacheable) {
            hash = TextMeasureCache.hash(fontId, sizeAndWeight, maxWidthQ4, maxLines, s);
            MeasuredSize hit = measureTextCache.get(hash, fontId, sizeAndWeight, maxWidthQ4, maxLines, s);
            if (hit != null) return hit;
        }
        MeasuredSize result = measureTextUncached(fs, bold, maxWidthQ4, maxLines, s);
        if (cacheable) measureTextCache.put(hash, fontId, sizeAndWeight, maxWidthQ4, maxLines, s, result);
        return result;
    }

    private MeasuredSize measureTextUncached(int fs, boolean bold, int maxWidthQ4, int maxLines, String s) {
        TextPaint paint = measurePaint;
        if (fs != cachedFmFontSizeQ4 || bold != cachedFmBold
                || Float.compare(scaledDensity, cachedFmScaledDensity) != 0) {
            paint.setTextSize(fontQ4ToPx(fs));
            paint.setTypeface(bold ? Typeface.DEFAULT_BOLD : Typeface.DEFAULT);
            paint.getFontMetricsInt(cachedFm);
            cachedSingleLineHeightPx = Math.max(0, cachedFm.bottom - cachedFm.top);
            cachedFmFontSizeQ4 = fs;
            cachedFmBold = bold;
            cachedFmScaledDensity = scaledDensity;
        }
        int maxPx = (maxWidthQ4 > 0) ? Math.max(1, q4ToPx(maxWidthQ4)) : Integer.MAX_VALUE;
        if (s.isEmpty()) {
            int measuredH = Math.min(Math.max(0, pxToQ4(cachedSingleLineHeightPx)), AmProtocol.AM_Q4_COORD_MAX);
            return new MeasuredSize(0, measuredH);
        }
        if (AndroidViewTypes.isSimplePrintableAscii(s)) {
            int desiredPx = (int) Math.ceil(paint.measureText(s));
            if (desiredPx <= maxPx) {
                int layoutWidthPx = Math.max(1, desiredPx);
                int measuredW = pxToQ4(layoutWidthPx);
                if (maxWidthQ4 > 0 && measuredW > maxWidthQ4) {
                    measuredW = maxWidthQ4;
                }
                int measuredH = pxToQ4(cachedSingleLineHeightPx);
                measuredW = Math.min(Math.max(0, measuredW), AmProtocol.AM_Q4_COORD_MAX);
                measuredH = Math.min(Math.max(0, measuredH), AmProtocol.AM_Q4_COORD_MAX);
                return new MeasuredSize(measuredW, measuredH);
            }
        }
        int desiredPx = (int) Math.ceil(Layout.getDesiredWidth(s, paint));
        int layoutWidthPx = Math.min(maxPx, Math.max(1, desiredPx));
        StaticLayout layout = StaticLayout.Builder
            .obtain(s, 0, s.length(), paint, layoutWidthPx)
            .setAlignment(Layout.Alignment.ALIGN_NORMAL)
            .setIncludePad(true)
            .setMaxLines(maxLines == 0 ? Integer.MAX_VALUE : maxLines)
            .build();
        int measuredW = pxToQ4(layoutWidthPx);
        if (maxWidthQ4 > 0 && measuredW > maxWidthQ4) {
            measuredW = maxWidthQ4;
        }
        int measuredH = pxToQ4(layout.getHeight());
        measuredW = Math.min(Math.max(0, measuredW), AmProtocol.AM_Q4_COORD_MAX);
        measuredH = Math.min(Math.max(0, measuredH), AmProtocol.AM_Q4_COORD_MAX);
        return new MeasuredSize(measuredW, measuredH);
    }

    @Override
    public void clearAll() {
        checkUiThread();
        /* Match original teardown order: cancel nav overlay and clear pending focus BEFORE
         * retiring nodes or removing views from mainLayer (which can trigger detach callbacks). */
        modalPresenter.onCandidateAborted();
        int cap = nodes.capacity();
        for (int i = 0; i < cap; i++) {
            if (!nodes.isSlotOccupied(i)) continue;
            long nid = nodes.keyAt(i);
            NodeRecord rec = nodes.valueAt(i);
            if (rec.kind == AmProtocol.VIEW_NATIVE) {
                destroyNativeHostedView(rec);
            }
            if (rec.kind == AmProtocol.VIEW_IMAGE) {
                cancelAndUnpinNodeImage(nid, rec);
            }
            retireNodeViewCallbacks(rec);
            if (rec.scrollView != null) AndroidViewTypes.retireScrollView(rec.scrollView);
            if (rec.textField != null) {
                rec.textField.suppressCallback = true;
                if (rec.view instanceof EditText) {
                    ((EditText) rec.view).clearComposingText();
                }
            }
            if (rec.toggle != null) {
                rec.toggle.suppressCallback = true;
            }
            if (rec.view.hasFocus()) {
                rec.view.clearFocus();
            }
        }
        dirtyImageCount = 0;
        applyBatchDepth = 0;
        dirtyBackgroundNodes.clear();
        pendingAssetNodes.clear();
        tintedChromeNodes.clear();
        mainLayer.setImportantForAccessibility(View.IMPORTANT_FOR_ACCESSIBILITY_AUTO);
        mainLayer.removeAllViews();
        modalPresenter.clearModalStack();
        nodes.clear();
        clearViewPools();
        activeRootId = 0L;
    }

    public long getActiveRootId() {
        return activeRootId;
    }

    public int getCurrentModalDepth() {
        return modalPresenter.getCurrentModalDepth();
    }
}
