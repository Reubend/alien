-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)
import AlienPrelude

namespace TouchExtracted

set_option linter.unusedVariables false
set_option linter.unusedSectionVars false

open AlienPrelude
variable [AValModel]

structure TouchLayoutV2Varlist where
  heights : List Int
  bit : List Int
  count : Int
  deriving Repr, DecidableEq

@[simp] def touch_layout_v2_make_varlist (__xal_var_heights : AVal) (__xal_var_bit : AVal) (__xal_var_count : AVal) : AVal := (aGuardTy (aIsI64Vec __xal_var_heights) __xal_var_heights (aGuardTy (aIsI64Vec __xal_var_bit) __xal_var_bit (aGuard (aIn61 __xal_var_count) (AVal.vec [AVal.sym "__struct_touch.layout_v2/varlist", __xal_var_heights, __xal_var_bit, __xal_var_count]))))
@[simp] def touch_layout_v2_varlist_p : AVal -> AVal
  | AVal.vec [AVal.sym "__struct_touch.layout_v2/varlist", _, _, _] => aTrue
  | _ => AVal.nil
@[simp] def touch_layout_v2_varlist_heights (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 1) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlist" 3) v) v (let __xal_ret := (aVecRef v (AVal.int 1)); (aGuardTy (aIsI64Vec __xal_ret) __xal_ret __xal_ret))
@[simp] def touch_layout_v2_varlist_with_heights (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlist" 3) v) v (aGuardTy (aIsI64Vec nv) nv (aVecSet v (AVal.int 1) nv))
@[simp] def touch_layout_v2_varlist_bit (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 2) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlist" 3) v) v (let __xal_ret := (aVecRef v (AVal.int 2)); (aGuardTy (aIsI64Vec __xal_ret) __xal_ret __xal_ret))
@[simp] def touch_layout_v2_varlist_with_bit (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlist" 3) v) v (aGuardTy (aIsI64Vec nv) nv (aVecSet v (AVal.int 2) nv))
@[simp] def touch_layout_v2_varlist_count (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 3) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlist" 3) v) v (aRet61 (aVecRef v (AVal.int 3)))
@[simp] def touch_layout_v2_varlist_with_count (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlist" 3) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 3) nv))

structure TouchLayoutV2Varlistwindow where
  first_idx : Int
  end_idx : Int
  window_origin_y_q4 : Int
  content_h_q4 : Int
  max_scroll_q4 : Int
  clamped_scroll_q4 : Int
  status : Int
  deriving Repr, DecidableEq

@[simp] def touch_layout_v2_make_varlistwindow (__xal_var_first_45_idx : AVal) (__xal_var_end_45_idx : AVal) (__xal_var_window_45_origin_45_y_45_q4 : AVal) (__xal_var_content_45_h_45_q4 : AVal) (__xal_var_max_45_scroll_45_q4 : AVal) (__xal_var_clamped_45_scroll_45_q4 : AVal) (__xal_var_status : AVal) : AVal := (aGuard (aIn61 __xal_var_first_45_idx) (aGuard (aIn61 __xal_var_end_45_idx) (aGuard (aIn61 __xal_var_window_45_origin_45_y_45_q4) (aGuard (aIn61 __xal_var_content_45_h_45_q4) (aGuard (aIn61 __xal_var_max_45_scroll_45_q4) (aGuard (aIn61 __xal_var_clamped_45_scroll_45_q4) (aGuard (aIn61 __xal_var_status) (AVal.vec [AVal.sym "__struct_touch.layout_v2/varlistwindow", __xal_var_first_45_idx, __xal_var_end_45_idx, __xal_var_window_45_origin_45_y_45_q4, __xal_var_content_45_h_45_q4, __xal_var_max_45_scroll_45_q4, __xal_var_clamped_45_scroll_45_q4, __xal_var_status]))))))))
@[simp] def touch_layout_v2_varlistwindow_p : AVal -> AVal
  | AVal.vec [AVal.sym "__struct_touch.layout_v2/varlistwindow", _, _, _, _, _, _, _] => aTrue
  | _ => AVal.nil
@[simp] def touch_layout_v2_varlistwindow_first_idx (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 1) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlistwindow" 7) v) v (aRet61 (aVecRef v (AVal.int 1)))
@[simp] def touch_layout_v2_varlistwindow_with_first_idx (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlistwindow" 7) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 1) nv))
@[simp] def touch_layout_v2_varlistwindow_end_idx (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 2) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlistwindow" 7) v) v (aRet61 (aVecRef v (AVal.int 2)))
@[simp] def touch_layout_v2_varlistwindow_with_end_idx (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlistwindow" 7) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 2) nv))
@[simp] def touch_layout_v2_varlistwindow_window_origin_y_q4 (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 3) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlistwindow" 7) v) v (aRet61 (aVecRef v (AVal.int 3)))
@[simp] def touch_layout_v2_varlistwindow_with_window_origin_y_q4 (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlistwindow" 7) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 3) nv))
@[simp] def touch_layout_v2_varlistwindow_content_h_q4 (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 4) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlistwindow" 7) v) v (aRet61 (aVecRef v (AVal.int 4)))
@[simp] def touch_layout_v2_varlistwindow_with_content_h_q4 (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlistwindow" 7) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 4) nv))
@[simp] def touch_layout_v2_varlistwindow_max_scroll_q4 (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 5) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlistwindow" 7) v) v (aRet61 (aVecRef v (AVal.int 5)))
@[simp] def touch_layout_v2_varlistwindow_with_max_scroll_q4 (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlistwindow" 7) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 5) nv))
@[simp] def touch_layout_v2_varlistwindow_clamped_scroll_q4 (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 6) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlistwindow" 7) v) v (aRet61 (aVecRef v (AVal.int 6)))
@[simp] def touch_layout_v2_varlistwindow_with_clamped_scroll_q4 (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlistwindow" 7) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 6) nv))
@[simp] def touch_layout_v2_varlistwindow_status (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 7) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlistwindow" 7) v) v (aRet61 (aVecRef v (AVal.int 7)))
@[simp] def touch_layout_v2_varlistwindow_with_status (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/varlistwindow" 7) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 7) nv))

structure TouchLayoutV2Flexwrapitem where
  main_base : Int
  main_min : Int
  main_max : Int
  cross_size : Int
  grow : Int
  shrink : Int
  deriving Repr, DecidableEq

@[simp] def touch_layout_v2_make_flexwrapitem (__xal_var_main_45_base : AVal) (__xal_var_main_45_min : AVal) (__xal_var_main_45_max : AVal) (__xal_var_cross_45_size : AVal) (__xal_var_grow : AVal) (__xal_var_shrink : AVal) : AVal := (aGuard (aIn64 __xal_var_main_45_base) (aGuard (aIn64 __xal_var_main_45_min) (aGuard (aIn64 __xal_var_main_45_max) (aGuard (aIn64 __xal_var_cross_45_size) (aGuard (aIn64 __xal_var_grow) (aGuard (aIn64 __xal_var_shrink) (AVal.rawStruct 0 "__struct_touch.layout_v2/flexwrapitem" [__xal_var_main_45_base, __xal_var_main_45_min, __xal_var_main_45_max, __xal_var_cross_45_size, __xal_var_grow, __xal_var_shrink])))))))
@[simp] def touch_layout_v2_flexwrapitem_p : AVal -> AVal
  | AVal.rawStruct 0 "__struct_touch.layout_v2/flexwrapitem" [_, _, _, _, _, _] => aTrue
  | _ => AVal.nil
@[simp] def touch_layout_v2_flexwrapitem_main_base (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 1) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwrapitem" 6) v) v (aVecRef v (AVal.int 1))
@[simp] def touch_layout_v2_flexwrapitem_with_main_base (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwrapitem" 6) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 1) nv))
@[simp] def touch_layout_v2_flexwrapitem_main_min (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 2) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwrapitem" 6) v) v (aVecRef v (AVal.int 2))
@[simp] def touch_layout_v2_flexwrapitem_with_main_min (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwrapitem" 6) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 2) nv))
@[simp] def touch_layout_v2_flexwrapitem_main_max (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 3) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwrapitem" 6) v) v (aVecRef v (AVal.int 3))
@[simp] def touch_layout_v2_flexwrapitem_with_main_max (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwrapitem" 6) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 3) nv))
@[simp] def touch_layout_v2_flexwrapitem_cross_size (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 4) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwrapitem" 6) v) v (aVecRef v (AVal.int 4))
@[simp] def touch_layout_v2_flexwrapitem_with_cross_size (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwrapitem" 6) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 4) nv))
@[simp] def touch_layout_v2_flexwrapitem_grow (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 5) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwrapitem" 6) v) v (aVecRef v (AVal.int 5))
@[simp] def touch_layout_v2_flexwrapitem_with_grow (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwrapitem" 6) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 5) nv))
@[simp] def touch_layout_v2_flexwrapitem_shrink (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 6) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwrapitem" 6) v) v (aVecRef v (AVal.int 6))
@[simp] def touch_layout_v2_flexwrapitem_with_shrink (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwrapitem" 6) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 6) nv))

structure TouchLayoutV2Flexwrapcfg where
  container_w : Int
  container_h : Int
  main_gap : Int
  cross_gap : Int
  is_column : Bool
  wrap_mode : Int
  justify_content : Int
  align_content : Int
  deriving Repr, DecidableEq

@[simp] def touch_layout_v2_make_flexwrapcfg (__xal_var_container_45_w : AVal) (__xal_var_container_45_h : AVal) (__xal_var_main_45_gap : AVal) (__xal_var_cross_45_gap : AVal) (__xal_var_is_45_column : AVal) (__xal_var_wrap_45_mode : AVal) (__xal_var_justify_45_content : AVal) (__xal_var_align_45_content : AVal) : AVal := (aGuard (aIn61 __xal_var_container_45_w) (aGuard (aIn61 __xal_var_container_45_h) (aGuard (aIn61 __xal_var_main_45_gap) (aGuard (aIn61 __xal_var_cross_45_gap) (aGuard (aIn61 __xal_var_wrap_45_mode) (aGuard (aIn61 __xal_var_justify_45_content) (aGuard (aIn61 __xal_var_align_45_content) (AVal.vec [AVal.sym "__struct_touch.layout_v2/flexwrapcfg", __xal_var_container_45_w, __xal_var_container_45_h, __xal_var_main_45_gap, __xal_var_cross_45_gap, __xal_var_is_45_column, __xal_var_wrap_45_mode, __xal_var_justify_45_content, __xal_var_align_45_content]))))))))
@[simp] def touch_layout_v2_flexwrapcfg_p : AVal -> AVal
  | AVal.vec [AVal.sym "__struct_touch.layout_v2/flexwrapcfg", _, _, _, _, _, _, _, _] => aTrue
  | _ => AVal.nil
@[simp] def touch_layout_v2_flexwrapcfg_container_w (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 1) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aRet61 (aVecRef v (AVal.int 1)))
@[simp] def touch_layout_v2_flexwrapcfg_with_container_w (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 1) nv))
@[simp] def touch_layout_v2_flexwrapcfg_container_h (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 2) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aRet61 (aVecRef v (AVal.int 2)))
@[simp] def touch_layout_v2_flexwrapcfg_with_container_h (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 2) nv))
@[simp] def touch_layout_v2_flexwrapcfg_main_gap (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 3) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aRet61 (aVecRef v (AVal.int 3)))
@[simp] def touch_layout_v2_flexwrapcfg_with_main_gap (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 3) nv))
@[simp] def touch_layout_v2_flexwrapcfg_cross_gap (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 4) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aRet61 (aVecRef v (AVal.int 4)))
@[simp] def touch_layout_v2_flexwrapcfg_with_cross_gap (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 4) nv))
@[simp] def touch_layout_v2_flexwrapcfg_is_column (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 5) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aVecRef v (AVal.int 5))
@[simp] def touch_layout_v2_flexwrapcfg_with_is_column (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aVecSet v (AVal.int 5) nv)
@[simp] def touch_layout_v2_flexwrapcfg_wrap_mode (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 6) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aRet61 (aVecRef v (AVal.int 6)))
@[simp] def touch_layout_v2_flexwrapcfg_with_wrap_mode (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 6) nv))
@[simp] def touch_layout_v2_flexwrapcfg_justify_content (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 7) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aRet61 (aVecRef v (AVal.int 7)))
@[simp] def touch_layout_v2_flexwrapcfg_with_justify_content (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 7) nv))
@[simp] def touch_layout_v2_flexwrapcfg_align_content (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 8) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aRet61 (aVecRef v (AVal.int 8)))
@[simp] def touch_layout_v2_flexwrapcfg_with_align_content (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapcfg" 8) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 8) nv))

structure TouchLayoutV2Flexwraprect where
  x : Int
  y : Int
  w : Int
  h : Int
  line_idx : Int
  deriving Repr, DecidableEq

@[simp] def touch_layout_v2_make_flexwraprect (__xal_var_x : AVal) (__xal_var_y : AVal) (__xal_var_w : AVal) (__xal_var_h : AVal) (__xal_var_line_45_idx : AVal) : AVal := (aGuard (aIn64 __xal_var_x) (aGuard (aIn64 __xal_var_y) (aGuard (aIn64 __xal_var_w) (aGuard (aIn64 __xal_var_h) (aGuard (aIn64 __xal_var_line_45_idx) (AVal.rawStruct 0 "__struct_touch.layout_v2/flexwraprect" [__xal_var_x, __xal_var_y, __xal_var_w, __xal_var_h, __xal_var_line_45_idx]))))))
@[simp] def touch_layout_v2_flexwraprect_p : AVal -> AVal
  | AVal.rawStruct 0 "__struct_touch.layout_v2/flexwraprect" [_, _, _, _, _] => aTrue
  | _ => AVal.nil
@[simp] def touch_layout_v2_flexwraprect_x (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 1) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwraprect" 5) v) v (aVecRef v (AVal.int 1))
@[simp] def touch_layout_v2_flexwraprect_with_x (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwraprect" 5) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 1) nv))
@[simp] def touch_layout_v2_flexwraprect_y (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 2) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwraprect" 5) v) v (aVecRef v (AVal.int 2))
@[simp] def touch_layout_v2_flexwraprect_with_y (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwraprect" 5) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 2) nv))
@[simp] def touch_layout_v2_flexwraprect_w (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 3) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwraprect" 5) v) v (aVecRef v (AVal.int 3))
@[simp] def touch_layout_v2_flexwraprect_with_w (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwraprect" 5) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 3) nv))
@[simp] def touch_layout_v2_flexwraprect_h (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 4) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwraprect" 5) v) v (aVecRef v (AVal.int 4))
@[simp] def touch_layout_v2_flexwraprect_with_h (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwraprect" 5) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 4) nv))
@[simp] def touch_layout_v2_flexwraprect_line_idx (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 5) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwraprect" 5) v) v (aVecRef v (AVal.int 5))
@[simp] def touch_layout_v2_flexwraprect_with_line_idx (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/flexwraprect" 5) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 5) nv))

structure TouchLayoutV2Flexwrapresult where
  rects : List TouchLayoutV2Flexwraprect
  content_w : Int
  content_h : Int
  line_count : Int
  deriving Repr, DecidableEq

@[simp] def touch_layout_v2_make_flexwrapresult (__xal_var_rects : AVal) (__xal_var_content_45_w : AVal) (__xal_var_content_45_h : AVal) (__xal_var_line_45_count : AVal) : AVal := (aGuardTy (aIsList __xal_var_rects) __xal_var_rects (aGuard (aIn61 __xal_var_content_45_w) (aGuard (aIn61 __xal_var_content_45_h) (aGuard (aIn61 __xal_var_line_45_count) (AVal.vec [AVal.sym "__struct_touch.layout_v2/flexwrapresult", __xal_var_rects, __xal_var_content_45_w, __xal_var_content_45_h, __xal_var_line_45_count])))))
@[simp] def touch_layout_v2_flexwrapresult_p : AVal -> AVal
  | AVal.vec [AVal.sym "__struct_touch.layout_v2/flexwrapresult", _, _, _, _] => aTrue
  | _ => AVal.nil
@[simp] def touch_layout_v2_flexwrapresult_rects (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 1) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapresult" 4) v) v (let __xal_ret := (aVecRef v (AVal.int 1)); (aGuardTy (aIsList __xal_ret) __xal_ret __xal_ret))
@[simp] def touch_layout_v2_flexwrapresult_with_rects (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapresult" 4) v) v (aGuardTy (aIsList nv) nv (aVecSet v (AVal.int 1) nv))
@[simp] def touch_layout_v2_flexwrapresult_content_w (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 2) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapresult" 4) v) v (aRet61 (aVecRef v (AVal.int 2)))
@[simp] def touch_layout_v2_flexwrapresult_with_content_w (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapresult" 4) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 2) nv))
@[simp] def touch_layout_v2_flexwrapresult_content_h (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 3) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapresult" 4) v) v (aRet61 (aVecRef v (AVal.int 3)))
@[simp] def touch_layout_v2_flexwrapresult_with_content_h (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapresult" 4) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 3) nv))
@[simp] def touch_layout_v2_flexwrapresult_line_count (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 4) | _ => aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapresult" 4) v) v (aRet61 (aVecRef v (AVal.int 4)))
@[simp] def touch_layout_v2_flexwrapresult_with_line_count (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsBoxedStruct "__struct_touch.layout_v2/flexwrapresult" 4) v) v (aGuard (aIn61 nv) (aVecSet v (AVal.int 4) nv))

structure TouchLayoutV2Physicalinsets where
  left : Int
  right : Int
  top : Int
  bottom : Int
  deriving Repr, DecidableEq

@[simp] def touch_layout_v2_make_physicalinsets (__xal_var_left : AVal) (__xal_var_right : AVal) (__xal_var_top : AVal) (__xal_var_bottom : AVal) : AVal := (aGuard (aIn64 __xal_var_left) (aGuard (aIn64 __xal_var_right) (aGuard (aIn64 __xal_var_top) (aGuard (aIn64 __xal_var_bottom) (AVal.rawStruct 0 "__struct_touch.layout_v2/physicalinsets" [__xal_var_left, __xal_var_right, __xal_var_top, __xal_var_bottom])))))
@[simp] def touch_layout_v2_physicalinsets_p : AVal -> AVal
  | AVal.rawStruct 0 "__struct_touch.layout_v2/physicalinsets" [_, _, _, _] => aTrue
  | _ => AVal.nil
@[simp] def touch_layout_v2_physicalinsets_left (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 1) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/physicalinsets" 4) v) v (aVecRef v (AVal.int 1))
@[simp] def touch_layout_v2_physicalinsets_with_left (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/physicalinsets" 4) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 1) nv))
@[simp] def touch_layout_v2_physicalinsets_right (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 2) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/physicalinsets" 4) v) v (aVecRef v (AVal.int 2))
@[simp] def touch_layout_v2_physicalinsets_with_right (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/physicalinsets" 4) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 2) nv))
@[simp] def touch_layout_v2_physicalinsets_top (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 3) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/physicalinsets" 4) v) v (aVecRef v (AVal.int 3))
@[simp] def touch_layout_v2_physicalinsets_with_top (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/physicalinsets" 4) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 3) nv))
@[simp] def touch_layout_v2_physicalinsets_bottom (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 4) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/physicalinsets" 4) v) v (aVecRef v (AVal.int 4))
@[simp] def touch_layout_v2_physicalinsets_with_bottom (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/physicalinsets" 4) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 4) nv))

structure TouchLayoutV2Layoutrect where
  x : Int
  y : Int
  w : Int
  h : Int
  deriving Repr, DecidableEq

@[simp] def touch_layout_v2_make_layoutrect (__xal_var_x : AVal) (__xal_var_y : AVal) (__xal_var_w : AVal) (__xal_var_h : AVal) : AVal := (aGuard (aIn64 __xal_var_x) (aGuard (aIn64 __xal_var_y) (aGuard (aIn64 __xal_var_w) (aGuard (aIn64 __xal_var_h) (AVal.rawStruct 0 "__struct_touch.layout_v2/layoutrect" [__xal_var_x, __xal_var_y, __xal_var_w, __xal_var_h])))))
@[simp] def touch_layout_v2_layoutrect_p : AVal -> AVal
  | AVal.rawStruct 0 "__struct_touch.layout_v2/layoutrect" [_, _, _, _] => aTrue
  | _ => AVal.nil
@[simp] def touch_layout_v2_layoutrect_x (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 1) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/layoutrect" 4) v) v (aVecRef v (AVal.int 1))
@[simp] def touch_layout_v2_layoutrect_with_x (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/layoutrect" 4) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 1) nv))
@[simp] def touch_layout_v2_layoutrect_y (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 2) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/layoutrect" 4) v) v (aVecRef v (AVal.int 2))
@[simp] def touch_layout_v2_layoutrect_with_y (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/layoutrect" 4) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 2) nv))
@[simp] def touch_layout_v2_layoutrect_w (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 3) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/layoutrect" 4) v) v (aVecRef v (AVal.int 3))
@[simp] def touch_layout_v2_layoutrect_with_w (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/layoutrect" 4) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 3) nv))
@[simp] def touch_layout_v2_layoutrect_h (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 4) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/layoutrect" 4) v) v (aVecRef v (AVal.int 4))
@[simp] def touch_layout_v2_layoutrect_with_h (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/layoutrect" 4) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 4) nv))

structure TouchLayoutV2Linespec where
  start : Int
  length : Int
  cross : Int
  deriving Repr, DecidableEq

@[simp] def touch_layout_v2_make_linespec (__xal_var_start : AVal) (__xal_var_length : AVal) (__xal_var_cross : AVal) : AVal := (aGuard (aIn64 __xal_var_start) (aGuard (aIn64 __xal_var_length) (aGuard (aIn64 __xal_var_cross) (AVal.rawStruct 0 "__struct_touch.layout_v2/linespec" [__xal_var_start, __xal_var_length, __xal_var_cross]))))
@[simp] def touch_layout_v2_linespec_p : AVal -> AVal
  | AVal.rawStruct 0 "__struct_touch.layout_v2/linespec" [_, _, _] => aTrue
  | _ => AVal.nil
@[simp] def touch_layout_v2_linespec_start (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 1) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/linespec" 3) v) v (aVecRef v (AVal.int 1))
@[simp] def touch_layout_v2_linespec_with_start (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/linespec" 3) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 1) nv))
@[simp] def touch_layout_v2_linespec_length (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 2) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/linespec" 3) v) v (aVecRef v (AVal.int 2))
@[simp] def touch_layout_v2_linespec_with_length (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/linespec" 3) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 2) nv))
@[simp] def touch_layout_v2_linespec_cross (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int 3) | _ => aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/linespec" 3) v) v (aVecRef v (AVal.int 3))
@[simp] def touch_layout_v2_linespec_with_cross (v : AVal) (nv : AVal) : AVal := aGuardTy ((aIsRawStruct 0 "__struct_touch.layout_v2/linespec" 3) v) v (aGuard (aIn64 nv) (aVecSet v (AVal.int 3) nv))

/-- Alien type: Int -/
def touch_proto_ids_am_q4_coord_max : AVal :=
  (aRet61 (AVal.int 536870911))

def touch_proto_ids_am_q4_coord_max_int : Int :=
  536870911

@[simp] def touch_proto_ids_am_q4_coord_max_typed : Int :=
  536870911

/-- Alien type: Int -/
def touch_proto_ids_am_lazy_item_h_min : AVal :=
  (aRet61 (AVal.int 16))

def touch_proto_ids_am_lazy_item_h_min_int : Int :=
  16

@[simp] def touch_proto_ids_am_lazy_item_h_min_typed : Int :=
  16

/-- Alien type: Int -/
def touch_proto_ids_am_lazy_item_h_max : AVal :=
  (aRet61 (AVal.int 65536))

def touch_proto_ids_am_lazy_item_h_max_int : Int :=
  65536

@[simp] def touch_proto_ids_am_lazy_item_h_max_typed : Int :=
  65536

/-- Alien type: (profile : Int) -> Bool -/
def touch_proto_ids_am_profile_valid_p (__xal_var_profile : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_profile) (let __xal_or := (aNumEq __xal_var_profile (AVal.int 0)); if aTruth __xal_or then __xal_or else (let __xal_or := (aNumEq __xal_var_profile (AVal.int 1)); if aTruth __xal_or then __xal_or else (aNumEq __xal_var_profile (AVal.int 2)))))

@[simp] def touch_proto_ids_am_profile_valid_p_typed (__xal_var_profile : Int) : Bool :=
  (((decide (__xal_var_profile = 0)) || (decide (__xal_var_profile = 1))) || (decide (__xal_var_profile = 2)))

/-- Alien type: (profile : Int) -> Int -/
def touch_proto_ids_am_profile_view_count (__xal_var_profile : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_profile) (aRet61 (if aTruth (let __xal_or := (aNumEq __xal_var_profile (AVal.int 0)); if aTruth __xal_or then __xal_or else (aNumEq __xal_var_profile (AVal.int 1))) then (AVal.int 12) else (if aTruth (aNumEq __xal_var_profile (AVal.int 2)) then (AVal.int 13) else (AVal.int 0)))))

@[simp] def touch_proto_ids_am_profile_view_count_typed (__xal_var_profile : Int) : Int :=
  (if _h : ((decide (__xal_var_profile = 0)) || (decide (__xal_var_profile = 1))) then 12 else (if _h : __xal_var_profile = 2 then 13 else 0))

/-- Alien type: (profile : Int) -> (kind : Int) -> Bool -/
def touch_proto_ids_am_profile_view_admitted_p (__xal_var_profile : AVal) (__xal_var_kind : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_profile) (aGuard (aIn61 __xal_var_kind) (if aTruth (aGe __xal_var_kind (AVal.int 0)) then (aLt __xal_var_kind (touch_proto_ids_am_profile_view_count __xal_var_profile)) else AVal.nil)))

@[simp] def touch_proto_ids_am_profile_view_admitted_p_typed (__xal_var_profile : Int) (__xal_var_kind : Int) : Bool :=
  (if _h : __xal_var_kind >= 0 then (decide (__xal_var_kind < (touch_proto_ids_am_profile_view_count_typed __xal_var_profile))) else false)

/-- Alien type: (profile : Int) -> (prop_id : Int) -> Bool -/
def touch_proto_ids_am_profile_prop_i32_p (__xal_var_profile : AVal) (__xal_var_prop_45_id : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_profile) (aGuard (aIn61 __xal_var_prop_45_id) (if aTruth (aNumEq __xal_var_profile (AVal.int 0)) then (if aTruth (aGe __xal_var_prop_45_id (AVal.int 1)) then (aLe __xal_var_prop_45_id (AVal.int 17)) else AVal.nil) else (if aTruth (aNumEq __xal_var_profile (AVal.int 1)) then (if aTruth (aGe __xal_var_prop_45_id (AVal.int 1)) then (aLe __xal_var_prop_45_id (AVal.int 22)) else AVal.nil) else (if aTruth (aNumEq __xal_var_profile (AVal.int 2)) then (if aTruth (aGe __xal_var_prop_45_id (AVal.int 1)) then (aLe __xal_var_prop_45_id (AVal.int 32)) else AVal.nil) else AVal.nil)))))

@[simp] def touch_proto_ids_am_profile_prop_i32_p_typed (__xal_var_profile : Int) (__xal_var_prop_45_id : Int) : Bool :=
  (if _h : __xal_var_profile = 0 then ((decide (__xal_var_prop_45_id >= 1)) && (decide (__xal_var_prop_45_id <= 17))) else (if _h : __xal_var_profile = 1 then ((decide (__xal_var_prop_45_id >= 1)) && (decide (__xal_var_prop_45_id <= 22))) else (if _h : __xal_var_profile = 2 then ((decide (__xal_var_prop_45_id >= 1)) && (decide (__xal_var_prop_45_id <= 32))) else false)))

/-- Alien type: (profile : Int) -> (prop_id : Int) -> Bool -/
def touch_proto_ids_am_profile_prop_str_p (__xal_var_profile : AVal) (__xal_var_prop_45_id : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_profile) (aGuard (aIn61 __xal_var_prop_45_id) (if aTruth (aNumEq __xal_var_profile (AVal.int 0)) then (if aTruth (aGe __xal_var_prop_45_id (AVal.int 100)) then (aLe __xal_var_prop_45_id (AVal.int 105)) else AVal.nil) else (if aTruth (aNumEq __xal_var_profile (AVal.int 1)) then (if aTruth (aGe __xal_var_prop_45_id (AVal.int 100)) then (aLe __xal_var_prop_45_id (AVal.int 107)) else AVal.nil) else (if aTruth (aNumEq __xal_var_profile (AVal.int 2)) then (if aTruth (aGe __xal_var_prop_45_id (AVal.int 100)) then (aLe __xal_var_prop_45_id (AVal.int 109)) else AVal.nil) else AVal.nil)))))

@[simp] def touch_proto_ids_am_profile_prop_str_p_typed (__xal_var_profile : Int) (__xal_var_prop_45_id : Int) : Bool :=
  (if _h : __xal_var_profile = 0 then ((decide (__xal_var_prop_45_id >= 100)) && (decide (__xal_var_prop_45_id <= 105))) else (if _h : __xal_var_profile = 1 then ((decide (__xal_var_prop_45_id >= 100)) && (decide (__xal_var_prop_45_id <= 107))) else (if _h : __xal_var_profile = 2 then ((decide (__xal_var_prop_45_id >= 100)) && (decide (__xal_var_prop_45_id <= 109))) else false)))

/-- Alien type: (profile : Int) -> (ev_kind : Int) -> Bool -/
def touch_proto_ids_am_profile_event_admitted_p (__xal_var_profile : AVal) (__xal_var_ev_45_kind : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_profile) (aGuard (aIn61 __xal_var_ev_45_kind) (let __xal_var_legacy := (if aTruth (aGe __xal_var_ev_45_kind (AVal.int 1)) then (aLe __xal_var_ev_45_kind (AVal.int 9)) else AVal.nil); (if aTruth (aNumEq __xal_var_profile (AVal.int 0)) then __xal_var_legacy else (if aTruth (aNumEq __xal_var_profile (AVal.int 1)) then (let __xal_or := __xal_var_legacy; if aTruth __xal_or then __xal_or else (if aTruth (aGe __xal_var_ev_45_kind (AVal.int 11)) then (aLe __xal_var_ev_45_kind (AVal.int 14)) else AVal.nil)) else (if aTruth (aNumEq __xal_var_profile (AVal.int 2)) then (let __xal_or := __xal_var_legacy; if aTruth __xal_or then __xal_or else (if aTruth (aGe __xal_var_ev_45_kind (AVal.int 11)) then (aLe __xal_var_ev_45_kind (AVal.int 19)) else AVal.nil)) else AVal.nil))))))

@[simp] def touch_proto_ids_am_profile_event_admitted_p_typed (__xal_var_profile : Int) (__xal_var_ev_45_kind : Int) : Bool :=
  (let __xal_var_legacy := ((decide (__xal_var_ev_45_kind >= 1)) && (decide (__xal_var_ev_45_kind <= 9))); (if _h : __xal_var_profile = 0 then __xal_var_legacy else (if _h : __xal_var_profile = 1 then (__xal_var_legacy || ((decide (__xal_var_ev_45_kind >= 11)) && (decide (__xal_var_ev_45_kind <= 14)))) else (if _h : __xal_var_profile = 2 then (__xal_var_legacy || ((decide (__xal_var_ev_45_kind >= 11)) && (decide (__xal_var_ev_45_kind <= 19)))) else false))))

/-- Alien type: (profile : Int) -> (view_kind : Int) -> (ev_kind : Int) -> Bool -/
def touch_proto_ids_am_profile_event_bindable_p (__xal_var_profile : AVal) (__xal_var_view_45_kind : AVal) (__xal_var_ev_45_kind : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_profile) (aGuard (aIn61 __xal_var_view_45_kind) (aGuard (aIn61 __xal_var_ev_45_kind) (if aTruth (aNot (touch_proto_ids_am_profile_view_admitted_p __xal_var_profile __xal_var_view_45_kind)) then AVal.nil else ((fun __xal_var_base __xal_var_w3 __xal_var_ui_45_gest => (if aTruth (aNumEq __xal_var_profile (AVal.int 0)) then __xal_var_base else (if aTruth (aNumEq __xal_var_profile (AVal.int 1)) then (let __xal_or := __xal_var_base; if aTruth __xal_or then __xal_or else __xal_var_w3) else (if aTruth (aNumEq __xal_var_profile (AVal.int 2)) then (let __xal_or := __xal_var_base; if aTruth __xal_or then __xal_or else (let __xal_or := __xal_var_w3; if aTruth __xal_or then __xal_or else (let __xal_or := __xal_var_ui_45_gest; if aTruth __xal_or then __xal_or else (if aTruth (aNumEq __xal_var_ev_45_kind (AVal.int 18)) then (aNumEq __xal_var_view_45_kind (AVal.int 12)) else AVal.nil)))) else AVal.nil)))) (if aTruth (aGe __xal_var_ev_45_kind (AVal.int 2)) then (aLe __xal_var_ev_45_kind (AVal.int 6)) else AVal.nil) (let __xal_or := (aNumEq __xal_var_ev_45_kind (AVal.int 11)); if aTruth __xal_or then __xal_or else (aNumEq __xal_var_ev_45_kind (AVal.int 12))) (let __xal_or := (aNumEq __xal_var_ev_45_kind (AVal.int 15)); if aTruth __xal_or then __xal_or else (let __xal_or := (aNumEq __xal_var_ev_45_kind (AVal.int 16)); if aTruth __xal_or then __xal_or else (aNumEq __xal_var_ev_45_kind (AVal.int 17)))))))))

def touch_proto_ids_am_profile_event_bindable_p_typed (__xal_var_profile : Int) (__xal_var_view_45_kind : Int) (__xal_var_ev_45_kind : Int) : Bool :=
  (if _h : (!(touch_proto_ids_am_profile_view_admitted_p_typed __xal_var_profile __xal_var_view_45_kind)) then false else (let __xal_pb_0 := ((decide (__xal_var_ev_45_kind >= 2)) && (decide (__xal_var_ev_45_kind <= 6))); (let __xal_pb_1 := ((decide (__xal_var_ev_45_kind = 11)) || (decide (__xal_var_ev_45_kind = 12))); (let __xal_pb_2 := (((decide (__xal_var_ev_45_kind = 15)) || (decide (__xal_var_ev_45_kind = 16))) || (decide (__xal_var_ev_45_kind = 17))); (let __xal_var_base := __xal_pb_0; (let __xal_var_w3 := __xal_pb_1; (let __xal_var_ui_45_gest := __xal_pb_2; (if _h : __xal_var_profile = 0 then __xal_var_base else (if _h : __xal_var_profile = 1 then (__xal_var_base || __xal_var_w3) else (if _h : __xal_var_profile = 2 then (((__xal_var_base || __xal_var_w3) || __xal_var_ui_45_gest) || ((decide (__xal_var_ev_45_kind = 18)) && (decide (__xal_var_view_45_kind = 12)))) else false))))))))))

/-- Alien type: (profile : Int) -> (eff_kind : Int) -> Bool -/
def touch_proto_ids_am_profile_effect_admitted_p (__xal_var_profile : AVal) (__xal_var_eff_45_kind : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_profile) (aGuard (aIn61 __xal_var_eff_45_kind) (if aTruth (let __xal_or := (aNumEq __xal_var_profile (AVal.int 0)); if aTruth __xal_or then __xal_or else (aNumEq __xal_var_profile (AVal.int 1))) then (if aTruth (aGe __xal_var_eff_45_kind (AVal.int 1)) then (aLe __xal_var_eff_45_kind (AVal.int 5)) else AVal.nil) else (if aTruth (aNumEq __xal_var_profile (AVal.int 2)) then (if aTruth (aGe __xal_var_eff_45_kind (AVal.int 1)) then (aLe __xal_var_eff_45_kind (AVal.int 6)) else AVal.nil) else AVal.nil))))

@[simp] def touch_proto_ids_am_profile_effect_admitted_p_typed (__xal_var_profile : Int) (__xal_var_eff_45_kind : Int) : Bool :=
  (if _h : ((decide (__xal_var_profile = 0)) || (decide (__xal_var_profile = 1))) then ((decide (__xal_var_eff_45_kind >= 1)) && (decide (__xal_var_eff_45_kind <= 5))) else (if _h : __xal_var_profile = 2 then ((decide (__xal_var_eff_45_kind >= 1)) && (decide (__xal_var_eff_45_kind <= 6))) else false))

/-- Alien type: (profile : Int) -> Int -/
def touch_proto_ids_am_profile_cap_mask (__xal_var_profile : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_profile) (aRet61 (if aTruth (let __xal_or := (aNumEq __xal_var_profile (AVal.int 0)); if aTruth __xal_or then __xal_or else (aNumEq __xal_var_profile (AVal.int 1))) then (AVal.int 31) else (if aTruth (aNumEq __xal_var_profile (AVal.int 2)) then (AVal.int 63) else (AVal.int 0)))))

@[simp] def touch_proto_ids_am_profile_cap_mask_typed (__xal_var_profile : Int) : Int :=
  (if _h : ((decide (__xal_var_profile = 0)) || (decide (__xal_var_profile = 1))) then 31 else (if _h : __xal_var_profile = 2 then 63 else 0))

/-- Alien type: (prop_id : Int) -> Bool -/
def touch_proto_ids_am_prop_is_i32 (__xal_var_prop_45_id : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_prop_45_id) (if aTruth (aGe __xal_var_prop_45_id (AVal.int 1)) then (aLe __xal_var_prop_45_id (AVal.int 17)) else AVal.nil))

@[simp] def touch_proto_ids_am_prop_is_i32_typed (__xal_var_prop_45_id : Int) : Bool :=
  ((decide (__xal_var_prop_45_id >= 1)) && (decide (__xal_var_prop_45_id <= 17)))

/-- Alien type: (prop_id : Int) -> Bool -/
def touch_proto_ids_am_prop_is_str (__xal_var_prop_45_id : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_prop_45_id) (if aTruth (aGe __xal_var_prop_45_id (AVal.int 100)) then (aLe __xal_var_prop_45_id (AVal.int 105)) else AVal.nil))

@[simp] def touch_proto_ids_am_prop_is_str_typed (__xal_var_prop_45_id : Int) : Bool :=
  ((decide (__xal_var_prop_45_id >= 100)) && (decide (__xal_var_prop_45_id <= 105)))

/-- Alien type: (prop_id : Int) -> Int -/
def touch_proto_ids_am_prop_i32_default (__xal_var_prop_45_id : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_prop_45_id) (aRet61 (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 2)) then (AVal.int 255) else (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 3)) then (AVal.int 224) else (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 4)) then (AVal.int 400) else (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 8)) then (AVal.int 255) else (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 11)) then (AVal.int 1) else (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 23)) then (AVal.int 256) else (AVal.int 0)))))))))

@[simp] def touch_proto_ids_am_prop_i32_default_typed (__xal_var_prop_45_id : Int) : Int :=
  (if _h : __xal_var_prop_45_id = 2 then 255 else (if _h : __xal_var_prop_45_id = 3 then 224 else (if _h : __xal_var_prop_45_id = 4 then 400 else (if _h : __xal_var_prop_45_id = 8 then 255 else (if _h : __xal_var_prop_45_id = 11 then 1 else (if _h : __xal_var_prop_45_id = 23 then 256 else 0))))))

/-- Alien type: (prop_id : Int) -> (val : Int) -> Bool -/
def touch_proto_ids_am_prop_i32_valid_p (__xal_var_prop_45_id : AVal) (__xal_var_val : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_prop_45_id) (aGuard (aIn61 __xal_var_val) (if aTruth (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 1)); if aTruth __xal_or then __xal_or else (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 2)); if aTruth __xal_or then __xal_or else (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 7)); if aTruth __xal_or then __xal_or else (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 9)); if aTruth __xal_or then __xal_or else (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 13)); if aTruth __xal_or then __xal_or else (aNumEq __xal_var_prop_45_id (AVal.int 16))))))) then (if aTruth (aGe __xal_var_val (AVal.int (-2147483648))) then (aLe __xal_var_val (AVal.int 2147483647)) else AVal.nil) else (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 3)) then (if aTruth (aGe __xal_var_val (AVal.int 16)) then (aLe __xal_var_val (AVal.int 4096)) else AVal.nil) else (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 4)) then (if aTruth (aGe __xal_var_val (AVal.int 100)) then (aLe __xal_var_val (AVal.int 900)) else AVal.nil) else (if aTruth (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 5)); if aTruth __xal_or then __xal_or else (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 6)); if aTruth __xal_or then __xal_or else (aNumEq __xal_var_prop_45_id (AVal.int 17)))) then (if aTruth (aGe __xal_var_val (AVal.int 0)) then (aLe __xal_var_val (AVal.int 536870911)) else AVal.nil) else (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 8)) then (if aTruth (aGe __xal_var_val (AVal.int 0)) then (aLe __xal_var_val (AVal.int 255)) else AVal.nil) else (if aTruth (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 10)); if aTruth __xal_or then __xal_or else (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 11)); if aTruth __xal_or then __xal_or else (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 12)); if aTruth __xal_or then __xal_or else (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 20)); if aTruth __xal_or then __xal_or else (aNumEq __xal_var_prop_45_id (AVal.int 32)))))) then (let __xal_or := (aNumEq __xal_var_val (AVal.int 0)); if aTruth __xal_or then __xal_or else (aNumEq __xal_var_val (AVal.int 1))) else (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 14)) then (if aTruth (aGe __xal_var_val (AVal.int 0)) then (aLe __xal_var_val (AVal.int 65535)) else AVal.nil) else (if aTruth (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 15)); if aTruth __xal_or then __xal_or else (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 18)); if aTruth __xal_or then __xal_or else (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 21)); if aTruth __xal_or then __xal_or else (aNumEq __xal_var_prop_45_id (AVal.int 29))))) then (if aTruth (aGe __xal_var_val (AVal.int 0)) then (aLe __xal_var_val (AVal.int 2)) else AVal.nil) else (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 19)) then (if aTruth (aGe __xal_var_val (AVal.int 0)) then (aLe __xal_var_val (AVal.int 256)) else AVal.nil) else (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 22)) then (if aTruth (aGe __xal_var_val (AVal.int 0)) then (aLe __xal_var_val (AVal.int 7)) else AVal.nil) else (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 23)) then (if aTruth (aGe __xal_var_val (AVal.int 16)) then (aLe __xal_var_val (AVal.int 4096)) else AVal.nil) else (if aTruth (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 24)); if aTruth __xal_or then __xal_or else (aNumEq __xal_var_prop_45_id (AVal.int 25))) then (if aTruth (aGe __xal_var_val (AVal.int (-536870912))) then (aLe __xal_var_val (AVal.int 536870911)) else AVal.nil) else (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 26)) then (if aTruth (aGe __xal_var_val (AVal.int (-5760))) then (aLe __xal_var_val (AVal.int 5760)) else AVal.nil) else (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 27)) then (if aTruth (aGe __xal_var_val (AVal.int 0)) then (aLe __xal_var_val (AVal.int 10000)) else AVal.nil) else (if aTruth (aNumEq __xal_var_prop_45_id (AVal.int 28)) then (if aTruth (aGe __xal_var_val (AVal.int 0)) then (aLe __xal_var_val (AVal.int 3)) else AVal.nil) else (if aTruth (let __xal_or := (aNumEq __xal_var_prop_45_id (AVal.int 30)); if aTruth __xal_or then __xal_or else (aNumEq __xal_var_prop_45_id (AVal.int 31))) then (if aTruth (aGe __xal_var_val (AVal.int 0)) then (aLe __xal_var_val (AVal.int 4)) else AVal.nil) else AVal.nil))))))))))))))))))

def touch_proto_ids_am_prop_i32_valid_p_typed (__xal_var_prop_45_id : Int) (__xal_var_val : Int) : Bool :=
  (if _h : ((((((decide (__xal_var_prop_45_id = 1)) || (decide (__xal_var_prop_45_id = 2))) || (decide (__xal_var_prop_45_id = 7))) || (decide (__xal_var_prop_45_id = 9))) || (decide (__xal_var_prop_45_id = 13))) || (decide (__xal_var_prop_45_id = 16))) then ((decide (__xal_var_val >= (-2147483648))) && (decide (__xal_var_val <= 2147483647))) else (if _h : __xal_var_prop_45_id = 3 then ((decide (__xal_var_val >= 16)) && (decide (__xal_var_val <= 4096))) else (if _h : __xal_var_prop_45_id = 4 then ((decide (__xal_var_val >= 100)) && (decide (__xal_var_val <= 900))) else (if _h : (((decide (__xal_var_prop_45_id = 5)) || (decide (__xal_var_prop_45_id = 6))) || (decide (__xal_var_prop_45_id = 17))) then ((decide (__xal_var_val >= 0)) && (decide (__xal_var_val <= 536870911))) else (if _h : __xal_var_prop_45_id = 8 then ((decide (__xal_var_val >= 0)) && (decide (__xal_var_val <= 255))) else (if _h : (((((decide (__xal_var_prop_45_id = 10)) || (decide (__xal_var_prop_45_id = 11))) || (decide (__xal_var_prop_45_id = 12))) || (decide (__xal_var_prop_45_id = 20))) || (decide (__xal_var_prop_45_id = 32))) then ((decide (__xal_var_val = 0)) || (decide (__xal_var_val = 1))) else (if _h : __xal_var_prop_45_id = 14 then ((decide (__xal_var_val >= 0)) && (decide (__xal_var_val <= 65535))) else (if _h : ((((decide (__xal_var_prop_45_id = 15)) || (decide (__xal_var_prop_45_id = 18))) || (decide (__xal_var_prop_45_id = 21))) || (decide (__xal_var_prop_45_id = 29))) then ((decide (__xal_var_val >= 0)) && (decide (__xal_var_val <= 2))) else (if _h : __xal_var_prop_45_id = 19 then ((decide (__xal_var_val >= 0)) && (decide (__xal_var_val <= 256))) else (if _h : __xal_var_prop_45_id = 22 then ((decide (__xal_var_val >= 0)) && (decide (__xal_var_val <= 7))) else (if _h : __xal_var_prop_45_id = 23 then ((decide (__xal_var_val >= 16)) && (decide (__xal_var_val <= 4096))) else (if _h : ((decide (__xal_var_prop_45_id = 24)) || (decide (__xal_var_prop_45_id = 25))) then ((decide (__xal_var_val >= (-536870912))) && (decide (__xal_var_val <= 536870911))) else (if _h : __xal_var_prop_45_id = 26 then ((decide (__xal_var_val >= (-5760))) && (decide (__xal_var_val <= 5760))) else (if _h : __xal_var_prop_45_id = 27 then ((decide (__xal_var_val >= 0)) && (decide (__xal_var_val <= 10000))) else (if _h : __xal_var_prop_45_id = 28 then ((decide (__xal_var_val >= 0)) && (decide (__xal_var_val <= 3))) else (if _h : ((decide (__xal_var_prop_45_id = 30)) || (decide (__xal_var_prop_45_id = 31))) then ((decide (__xal_var_val >= 0)) && (decide (__xal_var_val <= 4))) else false))))))))))))))))

/-- Alien type: (x : Int) -> Bool -/
def touch_proto_ids_am_i_mob_in_range (__xal_var_x : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_x) (if aTruth (aGe __xal_var_x (AVal.int (-288230376151711744))) then (aLe __xal_var_x (AVal.int 288230376151711743)) else AVal.nil))

@[simp] def touch_proto_ids_am_i_mob_in_range_typed (__xal_var_x : Int) : Bool :=
  ((decide (__xal_var_x >= (-288230376151711744))) && (decide (__xal_var_x <= 288230376151711743)))

/-- Alien type: (x : Int) -> (lo : Int) -> (hi : Int) -> Int -/
def touch_proto_ids_am_clamp_i64 (__xal_var_x : AVal) (__xal_var_lo : AVal) (__xal_var_hi : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_x) (aGuard (aIn61 __xal_var_lo) (aGuard (aIn61 __xal_var_hi) (aRet61 (if aTruth (aLt __xal_var_x __xal_var_lo) then __xal_var_lo else (if aTruth (aGt __xal_var_x __xal_var_hi) then __xal_var_hi else __xal_var_x))))))

@[simp] def touch_proto_ids_am_clamp_i64_typed (__xal_var_x : Int) (__xal_var_lo : Int) (__xal_var_hi : Int) : Int :=
  (if _h : __xal_var_x < __xal_var_lo then __xal_var_lo else (if _h : __xal_var_x > __xal_var_hi then __xal_var_hi else __xal_var_x))

/-- Alien type: (display_scale_q4 : Int) -> Int -/
def touch_proto_ids_am_lazy_max_window_span_q4 (__xal_var_display_45_scale_45_q4 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_display_45_scale_45_q4) (aRet61 (if aTruth (aLe __xal_var_display_45_scale_45_q4 (AVal.int 0)) then (AVal.int 0) else (aDiv (aMul (AVal.int 2097152) (AVal.int 256)) __xal_var_display_45_scale_45_q4))))

@[simp] def touch_proto_ids_am_lazy_max_window_span_q4_typed (__xal_var_display_45_scale_45_q4 : Int) : Int :=
  (if _h : __xal_var_display_45_scale_45_q4 <= 0 then 0 else (Int.fdiv (2097152 * 256) __xal_var_display_45_scale_45_q4))

/-- Alien type: (display_scale_q4 : Int) -> Int -/
def touch_proto_ids_am_lazy_phys_surface_q4 (__xal_var_display_45_scale_45_q4 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_display_45_scale_45_q4) (aRet61 (aMul (AVal.int 2) (touch_proto_ids_am_lazy_max_window_span_q4 __xal_var_display_45_scale_45_q4))))

@[simp] def touch_proto_ids_am_lazy_phys_surface_q4_typed (__xal_var_display_45_scale_45_q4 : Int) : Int :=
  (2 * (touch_proto_ids_am_lazy_max_window_span_q4_typed __xal_var_display_45_scale_45_q4))

/-- Alien type: (display_scale_q4 : Int) -> (item_h_q4 : Int) -> Int -/
def touch_proto_ids_am_lazy_max_rows (__xal_var_display_45_scale_45_q4 : AVal) (__xal_var_item_45_h_45_q4 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_display_45_scale_45_q4) (aGuard (aIn61 __xal_var_item_45_h_45_q4) (aRet61 (if aTruth (aLe __xal_var_item_45_h_45_q4 (AVal.int 0)) then (AVal.int 0) else (let __xal_var_by_45_span := (aDiv (touch_proto_ids_am_lazy_max_window_span_q4 __xal_var_display_45_scale_45_q4) __xal_var_item_45_h_45_q4); (if aTruth (aGt __xal_var_by_45_span (AVal.int 256)) then (AVal.int 256) else (if aTruth (aLt __xal_var_by_45_span (AVal.int 0)) then (AVal.int 0) else __xal_var_by_45_span)))))))

@[simp] def touch_proto_ids_am_lazy_max_rows_typed (__xal_var_display_45_scale_45_q4 : Int) (__xal_var_item_45_h_45_q4 : Int) : Int :=
  (if _h : __xal_var_item_45_h_45_q4 <= 0 then 0 else (let __xal_var_by_45_span := (Int.fdiv (touch_proto_ids_am_lazy_max_window_span_q4_typed __xal_var_display_45_scale_45_q4) __xal_var_item_45_h_45_q4); (if _h : __xal_var_by_45_span > 256 then 256 else (if _h : __xal_var_by_45_span < 0 then 0 else __xal_var_by_45_span))))

/-- Alien type: (total : Int) -> (viewport_h_q4 : Int) -> (item_h_q4 : Int) -> Int -/
def touch_proto_ids_am_lazy_worst_vis_rows (__xal_var_total : AVal) (__xal_var_viewport_45_h_45_q4 : AVal) (__xal_var_item_45_h_45_q4 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_total) (aGuard (aIn61 __xal_var_viewport_45_h_45_q4) (aGuard (aIn61 __xal_var_item_45_h_45_q4) (aRet61 (if aTruth (let __xal_or := (aLe __xal_var_total (AVal.int 0)); if aTruth __xal_or then __xal_or else (let __xal_or := (aLe __xal_var_viewport_45_h_45_q4 (AVal.int 0)); if aTruth __xal_or then __xal_or else (aLe __xal_var_item_45_h_45_q4 (AVal.int 0)))) then (AVal.int 0) else (let __xal_var_w := (aAdd (aDiv (aSub __xal_var_viewport_45_h_45_q4 (AVal.int 1)) __xal_var_item_45_h_45_q4) (AVal.int 2)); (if aTruth (aGt __xal_var_w __xal_var_total) then __xal_var_total else __xal_var_w)))))))

@[simp] def touch_proto_ids_am_lazy_worst_vis_rows_typed (__xal_var_total : Int) (__xal_var_viewport_45_h_45_q4 : Int) (__xal_var_item_45_h_45_q4 : Int) : Int :=
  (if _h : (((decide (__xal_var_total <= 0)) || (decide (__xal_var_viewport_45_h_45_q4 <= 0))) || (decide (__xal_var_item_45_h_45_q4 <= 0))) then 0 else (let __xal_var_w := ((Int.fdiv (__xal_var_viewport_45_h_45_q4 - 1) __xal_var_item_45_h_45_q4) + 2); (if _h : __xal_var_w > __xal_var_total then __xal_var_total else __xal_var_w)))

/-- Alien type: (window_origin_y_q4 : Int) -> (window_span_q4 : Int) -> (content_h_q4 : Int) -> (display_scale_q4 : Int) -> Int -/
def touch_proto_ids_am_lazy_logical_base_q4 (__xal_var_window_45_origin_45_y_45_q4 : AVal) (__xal_var_window_45_span_45_q4 : AVal) (__xal_var_content_45_h_45_q4 : AVal) (__xal_var_display_45_scale_45_q4 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_window_45_origin_45_y_45_q4) (aGuard (aIn61 __xal_var_window_45_span_45_q4) (aGuard (aIn61 __xal_var_content_45_h_45_q4) (aGuard (aIn61 __xal_var_display_45_scale_45_q4) (aRet61 (let __xal_var_s_45_phys := (touch_proto_ids_am_lazy_phys_surface_q4 __xal_var_display_45_scale_45_q4); (if aTruth (aLe __xal_var_content_45_h_45_q4 __xal_var_s_45_phys) then (AVal.int 0) else (let __xal_var_max_45_base := (aSub __xal_var_content_45_h_45_q4 __xal_var_s_45_phys); (let __xal_var_ideal := (aSub __xal_var_window_45_origin_45_y_45_q4 (aDiv (aSub __xal_var_s_45_phys __xal_var_window_45_span_45_q4) (AVal.int 2))); (touch_proto_ids_am_clamp_i64 __xal_var_ideal (AVal.int 0) __xal_var_max_45_base))))))))))

@[simp] def touch_proto_ids_am_lazy_logical_base_q4_typed (__xal_var_window_45_origin_45_y_45_q4 : Int) (__xal_var_window_45_span_45_q4 : Int) (__xal_var_content_45_h_45_q4 : Int) (__xal_var_display_45_scale_45_q4 : Int) : Int :=
  (let __xal_var_s_45_phys := (touch_proto_ids_am_lazy_phys_surface_q4_typed __xal_var_display_45_scale_45_q4); (if _h : __xal_var_content_45_h_45_q4 <= __xal_var_s_45_phys then 0 else (let __xal_var_max_45_base := (__xal_var_content_45_h_45_q4 - __xal_var_s_45_phys); (let __xal_var_ideal := (__xal_var_window_45_origin_45_y_45_q4 - (Int.fdiv (__xal_var_s_45_phys - __xal_var_window_45_span_45_q4) 2)); (touch_proto_ids_am_clamp_i64_typed __xal_var_ideal 0 __xal_var_max_45_base)))))

/-- Alien type: (y : Int) -> (content_h_q4 : Int) -> (list_frame_h_q4 : Int) -> (logical_base_y_q4 : Int) -> (s_phys : Int) -> (window_origin_y_q4 : Int) -> (window_span_q4 : Int) -> Bool -/
def touch_proto_ids_am_lazy_is_viewport_covered (__xal_var_y : AVal) (__xal_var_content_45_h_45_q4 : AVal) (__xal_var_list_45_frame_45_h_45_q4 : AVal) (__xal_var_logical_45_base_45_y_45_q4 : AVal) (__xal_var_s_45_phys : AVal) (__xal_var_window_45_origin_45_y_45_q4 : AVal) (__xal_var_window_45_span_45_q4 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_y) (aGuard (aIn61 __xal_var_content_45_h_45_q4) (aGuard (aIn61 __xal_var_list_45_frame_45_h_45_q4) (aGuard (aIn61 __xal_var_logical_45_base_45_y_45_q4) (aGuard (aIn61 __xal_var_s_45_phys) (aGuard (aIn61 __xal_var_window_45_origin_45_y_45_q4) (aGuard (aIn61 __xal_var_window_45_span_45_q4) (let __xal_var_raw_45_max := (aSub __xal_var_content_45_h_45_q4 __xal_var_list_45_frame_45_h_45_q4); (let __xal_var_max_45_scroll := (if aTruth (aLt __xal_var_raw_45_max (AVal.int 0)) then (AVal.int 0) else __xal_var_raw_45_max); (if aTruth (let __xal_or := (aLt __xal_var_y (AVal.int 0)); if aTruth __xal_or then __xal_or else (aGt __xal_var_y __xal_var_max_45_scroll)) then AVal.nil else (let __xal_var_need_45_start := (touch_proto_ids_am_clamp_i64 __xal_var_y (AVal.int 0) __xal_var_content_45_h_45_q4); (let __xal_var_need_45_end := (touch_proto_ids_am_clamp_i64 (aAdd __xal_var_y __xal_var_list_45_frame_45_h_45_q4) (AVal.int 0) __xal_var_content_45_h_45_q4); (if aTruth (aGe __xal_var_need_45_start __xal_var_need_45_end) then aTrue else ((fun __xal_var_surface_45_ok __xal_var_window_45_ok => (if aTruth __xal_var_surface_45_ok then __xal_var_window_45_ok else AVal.nil)) (let __xal_or := (aLe __xal_var_content_45_h_45_q4 __xal_var_s_45_phys); if aTruth __xal_or then __xal_or else (if aTruth (aGe __xal_var_y __xal_var_logical_45_base_45_y_45_q4) then (aLe (aAdd __xal_var_y __xal_var_list_45_frame_45_h_45_q4) (aAdd __xal_var_logical_45_base_45_y_45_q4 __xal_var_s_45_phys)) else AVal.nil)) (if aTruth (aGe __xal_var_need_45_start __xal_var_window_45_origin_45_y_45_q4) then (aLe __xal_var_need_45_end (aAdd __xal_var_window_45_origin_45_y_45_q4 __xal_var_window_45_span_45_q4)) else AVal.nil)))))))))))))))

def touch_proto_ids_am_lazy_is_viewport_covered_typed (__xal_var_y : Int) (__xal_var_content_45_h_45_q4 : Int) (__xal_var_list_45_frame_45_h_45_q4 : Int) (__xal_var_logical_45_base_45_y_45_q4 : Int) (__xal_var_s_45_phys : Int) (__xal_var_window_45_origin_45_y_45_q4 : Int) (__xal_var_window_45_span_45_q4 : Int) : Bool :=
  (let __xal_var_raw_45_max := (__xal_var_content_45_h_45_q4 - __xal_var_list_45_frame_45_h_45_q4); (let __xal_var_max_45_scroll := (if _h : __xal_var_raw_45_max < 0 then 0 else __xal_var_raw_45_max); (if _h : ((decide (__xal_var_y < 0)) || (decide (__xal_var_y > __xal_var_max_45_scroll))) then false else (let __xal_var_need_45_start := (touch_proto_ids_am_clamp_i64_typed __xal_var_y 0 __xal_var_content_45_h_45_q4); (let __xal_var_need_45_end := (touch_proto_ids_am_clamp_i64_typed (__xal_var_y + __xal_var_list_45_frame_45_h_45_q4) 0 __xal_var_content_45_h_45_q4); (if _h : __xal_var_need_45_start >= __xal_var_need_45_end then true else (let __xal_pb_0 := ((decide (__xal_var_content_45_h_45_q4 <= __xal_var_s_45_phys)) || ((decide (__xal_var_y >= __xal_var_logical_45_base_45_y_45_q4)) && (decide ((__xal_var_y + __xal_var_list_45_frame_45_h_45_q4) <= (__xal_var_logical_45_base_45_y_45_q4 + __xal_var_s_45_phys))))); (let __xal_pb_1 := ((decide (__xal_var_need_45_start >= __xal_var_window_45_origin_45_y_45_q4)) && (decide (__xal_var_need_45_end <= (__xal_var_window_45_origin_45_y_45_q4 + __xal_var_window_45_span_45_q4)))); (let __xal_var_surface_45_ok := __xal_pb_0; (let __xal_var_window_45_ok := __xal_pb_1; (__xal_var_surface_45_ok && __xal_var_window_45_ok)))))))))))

/-- Alien type: (cc : Int) -> Int -/
def touch_aot_arm64_enc_cc_invert (__xal_var_cc : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_cc) (aRet61 (aFxXor __xal_var_cc (AVal.int 1))))

def touch_aot_arm64_enc_cc_invert_int (__xal_var_cc : Int) : Int :=
  (aFxXorInt __xal_var_cc 1)

@[simp] def touch_aot_arm64_enc_cc_invert_typed (__xal_var_cc : Int) : Int :=
  (aFxXorInt __xal_var_cc 1)

/-- Alien type: (rn : Int) -> Int -/
def touch_aot_arm64_enc_ins_ret (__xal_var_rn : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_rn) (aRet61 (aFxOr (AVal.int 3596550144) (aFxShl __xal_var_rn (AVal.int 5)))))

def touch_aot_arm64_enc_ins_ret_int (__xal_var_rn : Int) : Int :=
  (aFxOrInt 3596550144 (aFxShlInt __xal_var_rn 5))

@[simp] def touch_aot_arm64_enc_ins_ret_typed (__xal_var_rn : Int) : Int :=
  (aFxOrInt 3596550144 (aFxShlInt __xal_var_rn 5))

/-- Alien type: Int -/
def touch_aot_arm64_enc_ins_nop : AVal :=
  (aRet61 (AVal.int 3573751839))

def touch_aot_arm64_enc_ins_nop_int : Int :=
  3573751839

@[simp] def touch_aot_arm64_enc_ins_nop_typed : Int :=
  3573751839

/-- Alien type: (rd : Int) -> (imm16 : Int) -> (hw : Int) -> Int -/
def touch_aot_arm64_enc_ins_movz (__xal_var_rd : AVal) (__xal_var_imm16 : AVal) (__xal_var_hw : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_rd) (aGuard (aIn61 __xal_var_imm16) (aGuard (aIn61 __xal_var_hw) (aRet61 (aFxOr (AVal.int 3531603968) (aFxOr (aFxShl __xal_var_hw (AVal.int 21)) (aFxOr (aFxShl (aFxAnd __xal_var_imm16 (AVal.int 65535)) (AVal.int 5)) __xal_var_rd)))))))

def touch_aot_arm64_enc_ins_movz_int (__xal_var_rd : Int) (__xal_var_imm16 : Int) (__xal_var_hw : Int) : Int :=
  (aFxOrInt 3531603968 (aFxOrInt (aFxShlInt __xal_var_hw 21) (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm16 65535) 5) __xal_var_rd)))

@[simp] def touch_aot_arm64_enc_ins_movz_typed (__xal_var_rd : Int) (__xal_var_imm16 : Int) (__xal_var_hw : Int) : Int :=
  (aFxOrInt 3531603968 (aFxOrInt (aFxShlInt __xal_var_hw 21) (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm16 65535) 5) __xal_var_rd)))

/-- Alien type: (rd : Int) -> (imm16 : Int) -> (hw : Int) -> Int -/
def touch_aot_arm64_enc_ins_movn (__xal_var_rd : AVal) (__xal_var_imm16 : AVal) (__xal_var_hw : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_rd) (aGuard (aIn61 __xal_var_imm16) (aGuard (aIn61 __xal_var_hw) (aRet61 (aFxOr (AVal.int 2457862144) (aFxOr (aFxShl __xal_var_hw (AVal.int 21)) (aFxOr (aFxShl (aFxAnd __xal_var_imm16 (AVal.int 65535)) (AVal.int 5)) __xal_var_rd)))))))

def touch_aot_arm64_enc_ins_movn_int (__xal_var_rd : Int) (__xal_var_imm16 : Int) (__xal_var_hw : Int) : Int :=
  (aFxOrInt 2457862144 (aFxOrInt (aFxShlInt __xal_var_hw 21) (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm16 65535) 5) __xal_var_rd)))

@[simp] def touch_aot_arm64_enc_ins_movn_typed (__xal_var_rd : Int) (__xal_var_imm16 : Int) (__xal_var_hw : Int) : Int :=
  (aFxOrInt 2457862144 (aFxOrInt (aFxShlInt __xal_var_hw 21) (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm16 65535) 5) __xal_var_rd)))

/-- Alien type: (rd : Int) -> (imm16 : Int) -> (hw : Int) -> Int -/
def touch_aot_arm64_enc_ins_movk (__xal_var_rd : AVal) (__xal_var_imm16 : AVal) (__xal_var_hw : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_rd) (aGuard (aIn61 __xal_var_imm16) (aGuard (aIn61 __xal_var_hw) (aRet61 (aFxOr (AVal.int 4068474880) (aFxOr (aFxShl __xal_var_hw (AVal.int 21)) (aFxOr (aFxShl (aFxAnd __xal_var_imm16 (AVal.int 65535)) (AVal.int 5)) __xal_var_rd)))))))

def touch_aot_arm64_enc_ins_movk_int (__xal_var_rd : Int) (__xal_var_imm16 : Int) (__xal_var_hw : Int) : Int :=
  (aFxOrInt 4068474880 (aFxOrInt (aFxShlInt __xal_var_hw 21) (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm16 65535) 5) __xal_var_rd)))

@[simp] def touch_aot_arm64_enc_ins_movk_typed (__xal_var_rd : Int) (__xal_var_imm16 : Int) (__xal_var_hw : Int) : Int :=
  (aFxOrInt 4068474880 (aFxOrInt (aFxShlInt __xal_var_hw 21) (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm16 65535) 5) __xal_var_rd)))

/-- Alien type: (rd : Int) -> (rm : Int) -> Int -/
def touch_aot_arm64_enc_ins_mov (__xal_var_rd : AVal) (__xal_var_rm : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_rd) (aGuard (aIn61 __xal_var_rm) (aRet61 (aFxOr (AVal.int 2852127712) (aFxOr (aFxShl __xal_var_rm (AVal.int 16)) __xal_var_rd)))))

def touch_aot_arm64_enc_ins_mov_int (__xal_var_rd : Int) (__xal_var_rm : Int) : Int :=
  (aFxOrInt 2852127712 (aFxOrInt (aFxShlInt __xal_var_rm 16) __xal_var_rd))

@[simp] def touch_aot_arm64_enc_ins_mov_typed (__xal_var_rd : Int) (__xal_var_rm : Int) : Int :=
  (aFxOrInt 2852127712 (aFxOrInt (aFxShlInt __xal_var_rm 16) __xal_var_rd))

/-- Alien type: (rd : Int) -> (rn : Int) -> (imm12 : Int) -> Int -/
def touch_aot_arm64_enc_ins_add_imm (__xal_var_rd : AVal) (__xal_var_rn : AVal) (__xal_var_imm12 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_rd) (aGuard (aIn61 __xal_var_rn) (aGuard (aIn61 __xal_var_imm12) (aRet61 (aFxOr (AVal.int 2432696320) (aFxOr (aFxShl (aFxAnd __xal_var_imm12 (AVal.int 4095)) (AVal.int 10)) (aFxOr (aFxShl __xal_var_rn (AVal.int 5)) __xal_var_rd)))))))

def touch_aot_arm64_enc_ins_add_imm_int (__xal_var_rd : Int) (__xal_var_rn : Int) (__xal_var_imm12 : Int) : Int :=
  (aFxOrInt 2432696320 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm12 4095) 10) (aFxOrInt (aFxShlInt __xal_var_rn 5) __xal_var_rd)))

@[simp] def touch_aot_arm64_enc_ins_add_imm_typed (__xal_var_rd : Int) (__xal_var_rn : Int) (__xal_var_imm12 : Int) : Int :=
  (aFxOrInt 2432696320 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm12 4095) 10) (aFxOrInt (aFxShlInt __xal_var_rn 5) __xal_var_rd)))

/-- Alien type: (rd : Int) -> (rn : Int) -> (imm12 : Int) -> Int -/
def touch_aot_arm64_enc_ins_sub_imm (__xal_var_rd : AVal) (__xal_var_rn : AVal) (__xal_var_imm12 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_rd) (aGuard (aIn61 __xal_var_rn) (aGuard (aIn61 __xal_var_imm12) (aRet61 (aFxOr (AVal.int 3506438144) (aFxOr (aFxShl (aFxAnd __xal_var_imm12 (AVal.int 4095)) (AVal.int 10)) (aFxOr (aFxShl __xal_var_rn (AVal.int 5)) __xal_var_rd)))))))

def touch_aot_arm64_enc_ins_sub_imm_int (__xal_var_rd : Int) (__xal_var_rn : Int) (__xal_var_imm12 : Int) : Int :=
  (aFxOrInt 3506438144 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm12 4095) 10) (aFxOrInt (aFxShlInt __xal_var_rn 5) __xal_var_rd)))

@[simp] def touch_aot_arm64_enc_ins_sub_imm_typed (__xal_var_rd : Int) (__xal_var_rn : Int) (__xal_var_imm12 : Int) : Int :=
  (aFxOrInt 3506438144 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm12 4095) 10) (aFxOrInt (aFxShlInt __xal_var_rn 5) __xal_var_rd)))

/-- Alien type: (rd : Int) -> (rn : Int) -> (imm12 : Int) -> Int -/
def touch_aot_arm64_enc_ins_adds_imm (__xal_var_rd : AVal) (__xal_var_rn : AVal) (__xal_var_imm12 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_rd) (aGuard (aIn61 __xal_var_rn) (aGuard (aIn61 __xal_var_imm12) (aRet61 (aFxOr (AVal.int 2969567232) (aFxOr (aFxShl (aFxAnd __xal_var_imm12 (AVal.int 4095)) (AVal.int 10)) (aFxOr (aFxShl __xal_var_rn (AVal.int 5)) __xal_var_rd)))))))

def touch_aot_arm64_enc_ins_adds_imm_int (__xal_var_rd : Int) (__xal_var_rn : Int) (__xal_var_imm12 : Int) : Int :=
  (aFxOrInt 2969567232 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm12 4095) 10) (aFxOrInt (aFxShlInt __xal_var_rn 5) __xal_var_rd)))

@[simp] def touch_aot_arm64_enc_ins_adds_imm_typed (__xal_var_rd : Int) (__xal_var_rn : Int) (__xal_var_imm12 : Int) : Int :=
  (aFxOrInt 2969567232 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm12 4095) 10) (aFxOrInt (aFxShlInt __xal_var_rn 5) __xal_var_rd)))

/-- Alien type: (rd : Int) -> (rn : Int) -> (imm12 : Int) -> Int -/
def touch_aot_arm64_enc_ins_subs_imm (__xal_var_rd : AVal) (__xal_var_rn : AVal) (__xal_var_imm12 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_rd) (aGuard (aIn61 __xal_var_rn) (aGuard (aIn61 __xal_var_imm12) (aRet61 (aFxOr (AVal.int 4043309056) (aFxOr (aFxShl (aFxAnd __xal_var_imm12 (AVal.int 4095)) (AVal.int 10)) (aFxOr (aFxShl __xal_var_rn (AVal.int 5)) __xal_var_rd)))))))

def touch_aot_arm64_enc_ins_subs_imm_int (__xal_var_rd : Int) (__xal_var_rn : Int) (__xal_var_imm12 : Int) : Int :=
  (aFxOrInt 4043309056 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm12 4095) 10) (aFxOrInt (aFxShlInt __xal_var_rn 5) __xal_var_rd)))

@[simp] def touch_aot_arm64_enc_ins_subs_imm_typed (__xal_var_rd : Int) (__xal_var_rn : Int) (__xal_var_imm12 : Int) : Int :=
  (aFxOrInt 4043309056 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm12 4095) 10) (aFxOrInt (aFxShlInt __xal_var_rn 5) __xal_var_rd)))

/-- Alien type: (rn : Int) -> (imm12 : Int) -> Int -/
def touch_aot_arm64_enc_ins_cmp_imm (__xal_var_rn : AVal) (__xal_var_imm12 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_rn) (aGuard (aIn61 __xal_var_imm12) (aRet61 (aFxOr (AVal.int 4043309087) (aFxOr (aFxShl (aFxAnd __xal_var_imm12 (AVal.int 4095)) (AVal.int 10)) (aFxShl __xal_var_rn (AVal.int 5)))))))

def touch_aot_arm64_enc_ins_cmp_imm_int (__xal_var_rn : Int) (__xal_var_imm12 : Int) : Int :=
  (aFxOrInt 4043309087 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm12 4095) 10) (aFxShlInt __xal_var_rn 5)))

@[simp] def touch_aot_arm64_enc_ins_cmp_imm_typed (__xal_var_rn : Int) (__xal_var_imm12 : Int) : Int :=
  (aFxOrInt 4043309087 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm12 4095) 10) (aFxShlInt __xal_var_rn 5)))

/-- Alien type: (rn : Int) -> (imm12 : Int) -> Int -/
def touch_aot_arm64_enc_ins_cmn_imm (__xal_var_rn : AVal) (__xal_var_imm12 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_rn) (aGuard (aIn61 __xal_var_imm12) (aRet61 (aFxOr (AVal.int 2969567263) (aFxOr (aFxShl (aFxAnd __xal_var_imm12 (AVal.int 4095)) (AVal.int 10)) (aFxShl __xal_var_rn (AVal.int 5)))))))

def touch_aot_arm64_enc_ins_cmn_imm_int (__xal_var_rn : Int) (__xal_var_imm12 : Int) : Int :=
  (aFxOrInt 2969567263 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm12 4095) 10) (aFxShlInt __xal_var_rn 5)))

@[simp] def touch_aot_arm64_enc_ins_cmn_imm_typed (__xal_var_rn : Int) (__xal_var_imm12 : Int) : Int :=
  (aFxOrInt 2969567263 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_imm12 4095) 10) (aFxShlInt __xal_var_rn 5)))

/-- Alien type: (rd : Int) -> (cond_code : Int) -> Int -/
def touch_aot_arm64_enc_ins_cset (__xal_var_rd : AVal) (__xal_var_cond_45_code : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_rd) (aGuard (aIn61 __xal_var_cond_45_code) (aRet61 (aFxOr (AVal.int 2594113504) (aFxOr (aFxShl (aFxXor __xal_var_cond_45_code (AVal.int 1)) (AVal.int 12)) __xal_var_rd)))))

def touch_aot_arm64_enc_ins_cset_int (__xal_var_rd : Int) (__xal_var_cond_45_code : Int) : Int :=
  (aFxOrInt 2594113504 (aFxOrInt (aFxShlInt (aFxXorInt __xal_var_cond_45_code 1) 12) __xal_var_rd))

@[simp] def touch_aot_arm64_enc_ins_cset_typed (__xal_var_rd : Int) (__xal_var_cond_45_code : Int) : Int :=
  (aFxOrInt 2594113504 (aFxOrInt (aFxShlInt (aFxXorInt __xal_var_cond_45_code 1) 12) __xal_var_rd))

/-- Alien type: (rd : Int) -> (rn : Int) -> (rm : Int) -> (cond_code : Int) -> Int -/
def touch_aot_arm64_enc_ins_csel (__xal_var_rd : AVal) (__xal_var_rn : AVal) (__xal_var_rm : AVal) (__xal_var_cond_45_code : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_rd) (aGuard (aIn61 __xal_var_rn) (aGuard (aIn61 __xal_var_rm) (aGuard (aIn61 __xal_var_cond_45_code) (aRet61 (aFxOr (AVal.int 2592079872) (aFxOr (aFxShl __xal_var_rm (AVal.int 16)) (aFxOr (aFxShl (aFxAnd __xal_var_cond_45_code (AVal.int 15)) (AVal.int 12)) (aFxOr (aFxShl __xal_var_rn (AVal.int 5)) __xal_var_rd)))))))))

def touch_aot_arm64_enc_ins_csel_int (__xal_var_rd : Int) (__xal_var_rn : Int) (__xal_var_rm : Int) (__xal_var_cond_45_code : Int) : Int :=
  (aFxOrInt 2592079872 (aFxOrInt (aFxShlInt __xal_var_rm 16) (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_cond_45_code 15) 12) (aFxOrInt (aFxShlInt __xal_var_rn 5) __xal_var_rd))))

@[simp] def touch_aot_arm64_enc_ins_csel_typed (__xal_var_rd : Int) (__xal_var_rn : Int) (__xal_var_rm : Int) (__xal_var_cond_45_code : Int) : Int :=
  (aFxOrInt 2592079872 (aFxOrInt (aFxShlInt __xal_var_rm 16) (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_cond_45_code 15) 12) (aFxOrInt (aFxShlInt __xal_var_rn 5) __xal_var_rd))))

/-- Alien type: (rt : Int) -> (rn : Int) -> (uimm12 : Int) -> Int -/
def touch_aot_arm64_enc_ins_ldr_x (__xal_var_rt : AVal) (__xal_var_rn : AVal) (__xal_var_uimm12 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_rt) (aGuard (aIn61 __xal_var_rn) (aGuard (aIn61 __xal_var_uimm12) (aRet61 (aFxOr (AVal.int 4181721088) (aFxOr (aFxShl (aFxAnd __xal_var_uimm12 (AVal.int 4095)) (AVal.int 10)) (aFxOr (aFxShl __xal_var_rn (AVal.int 5)) __xal_var_rt)))))))

def touch_aot_arm64_enc_ins_ldr_x_int (__xal_var_rt : Int) (__xal_var_rn : Int) (__xal_var_uimm12 : Int) : Int :=
  (aFxOrInt 4181721088 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_uimm12 4095) 10) (aFxOrInt (aFxShlInt __xal_var_rn 5) __xal_var_rt)))

@[simp] def touch_aot_arm64_enc_ins_ldr_x_typed (__xal_var_rt : Int) (__xal_var_rn : Int) (__xal_var_uimm12 : Int) : Int :=
  (aFxOrInt 4181721088 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_uimm12 4095) 10) (aFxOrInt (aFxShlInt __xal_var_rn 5) __xal_var_rt)))

/-- Alien type: (rt : Int) -> (rn : Int) -> (uimm12 : Int) -> Int -/
def touch_aot_arm64_enc_ins_str_x (__xal_var_rt : AVal) (__xal_var_rn : AVal) (__xal_var_uimm12 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_rt) (aGuard (aIn61 __xal_var_rn) (aGuard (aIn61 __xal_var_uimm12) (aRet61 (aFxOr (AVal.int 4177526784) (aFxOr (aFxShl (aFxAnd __xal_var_uimm12 (AVal.int 4095)) (AVal.int 10)) (aFxOr (aFxShl __xal_var_rn (AVal.int 5)) __xal_var_rt)))))))

def touch_aot_arm64_enc_ins_str_x_int (__xal_var_rt : Int) (__xal_var_rn : Int) (__xal_var_uimm12 : Int) : Int :=
  (aFxOrInt 4177526784 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_uimm12 4095) 10) (aFxOrInt (aFxShlInt __xal_var_rn 5) __xal_var_rt)))

@[simp] def touch_aot_arm64_enc_ins_str_x_typed (__xal_var_rt : Int) (__xal_var_rn : Int) (__xal_var_uimm12 : Int) : Int :=
  (aFxOrInt 4177526784 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_uimm12 4095) 10) (aFxOrInt (aFxShlInt __xal_var_rn 5) __xal_var_rt)))

/-- Alien type: (simm26 : Int) -> Int -/
def touch_aot_arm64_enc_ins_b (__xal_var_simm26 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_simm26) (aRet61 (aFxOr (AVal.int 335544320) (aFxAnd __xal_var_simm26 (AVal.int 67108863)))))

def touch_aot_arm64_enc_ins_b_int (__xal_var_simm26 : Int) : Int :=
  (aFxOrInt 335544320 (aFxAndInt __xal_var_simm26 67108863))

@[simp] def touch_aot_arm64_enc_ins_b_typed (__xal_var_simm26 : Int) : Int :=
  (aFxOrInt 335544320 (aFxAndInt __xal_var_simm26 67108863))

/-- Alien type: (simm26 : Int) -> Int -/
def touch_aot_arm64_enc_ins_bl (__xal_var_simm26 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_simm26) (aRet61 (aFxOr (AVal.int 2483027968) (aFxAnd __xal_var_simm26 (AVal.int 67108863)))))

def touch_aot_arm64_enc_ins_bl_int (__xal_var_simm26 : Int) : Int :=
  (aFxOrInt 2483027968 (aFxAndInt __xal_var_simm26 67108863))

@[simp] def touch_aot_arm64_enc_ins_bl_typed (__xal_var_simm26 : Int) : Int :=
  (aFxOrInt 2483027968 (aFxAndInt __xal_var_simm26 67108863))

/-- Alien type: (cond_code : Int) -> (simm19 : Int) -> Int -/
def touch_aot_arm64_enc_ins_bcond (__xal_var_cond_45_code : AVal) (__xal_var_simm19 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_cond_45_code) (aGuard (aIn61 __xal_var_simm19) (aRet61 (aFxOr (AVal.int 1409286144) (aFxOr (aFxShl (aFxAnd __xal_var_simm19 (AVal.int 524287)) (AVal.int 5)) (aFxAnd __xal_var_cond_45_code (AVal.int 15)))))))

def touch_aot_arm64_enc_ins_bcond_int (__xal_var_cond_45_code : Int) (__xal_var_simm19 : Int) : Int :=
  (aFxOrInt 1409286144 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_simm19 524287) 5) (aFxAndInt __xal_var_cond_45_code 15)))

@[simp] def touch_aot_arm64_enc_ins_bcond_typed (__xal_var_cond_45_code : Int) (__xal_var_simm19 : Int) : Int :=
  (aFxOrInt 1409286144 (aFxOrInt (aFxShlInt (aFxAndInt __xal_var_simm19 524287) 5) (aFxAndInt __xal_var_cond_45_code 15)))

/-- Alien type: (h_q4 : Int) -> Int -/
def touch_layout_v2_varlist_clamp_height (__xal_var_h_45_q4 : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_h_45_q4) (aRet61 (touch_proto_ids_am_clamp_i64 __xal_var_h_45_q4 touch_proto_ids_am_lazy_item_h_min touch_proto_ids_am_lazy_item_h_max)))

@[simp] def touch_layout_v2_varlist_clamp_height_typed (__xal_var_h_45_q4 : Int) : Int :=
  (touch_proto_ids_am_clamp_i64_typed __xal_var_h_45_q4 touch_proto_ids_am_lazy_item_h_min_typed touch_proto_ids_am_lazy_item_h_max_typed)

/-- Alien type: (v : Int) -> Int -/
def touch_layout_v2_lv2_len (__xal_var_v : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_v) (aRet61 (if aTruth (aNumEq (aFxAnd __xal_var_v (AVal.int (-536870912))) (AVal.int 0)) then __xal_var_v else (touch_proto_ids_am_clamp_i64 __xal_var_v (AVal.int 0) touch_proto_ids_am_q4_coord_max))))

@[simp] def touch_layout_v2_lv2_len_typed (__xal_var_v : Int) : Int :=
  (if _h : (aFxAndInt __xal_var_v (-536870912)) = 0 then __xal_var_v else (touch_proto_ids_am_clamp_i64_typed __xal_var_v 0 touch_proto_ids_am_q4_coord_max_typed))

/-- Alien type: (container_w : Int) -> (x : Int) -> (w : Int) -> Int -/
def touch_layout_v2_layout_mirror_rtl_x (__xal_var_container_45_w : AVal) (__xal_var_x : AVal) (__xal_var_w : AVal) : AVal :=
  (aGuard (aIn61 __xal_var_container_45_w) (aGuard (aIn61 __xal_var_x) (aGuard (aIn61 __xal_var_w) (aRet61 (aFxSub (aFxSub __xal_var_container_45_w __xal_var_x) __xal_var_w)))))

def touch_layout_v2_layout_mirror_rtl_x_int (__xal_var_container_45_w : Int) (__xal_var_x : Int) (__xal_var_w : Int) : Int :=
  (aFxSubInt (aFxSubInt __xal_var_container_45_w __xal_var_x) __xal_var_w)

@[simp] def touch_layout_v2_layout_mirror_rtl_x_typed (__xal_var_container_45_w : Int) (__xal_var_x : Int) (__xal_var_w : Int) : Int :=
  (aFxSubInt (aFxSubInt __xal_var_container_45_w __xal_var_x) __xal_var_w)

end TouchExtracted
