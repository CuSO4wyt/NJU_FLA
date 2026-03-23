#Q = {start,scan_a,copy_b,rewind0_trailing,rewind0_left,rewind0_to_start,rewind1_trailing,rewind1_left,rewind1_to_start,find_a,emit_loop,reset_t1_trail,reset_t1_left,reset_t1_to_start,reset_t0_trail,reset_t0_left,reset_t0_to_start,cleanup_move_to_start,cleanup_mark_start,cleanup_clear_rest,cleanup_return_to_start,prep_t2_trail,prep_t2_left,prep_t2_to_start,copy_result,illegal_start,illegal_mark_start,illegal_clear_rest,illegal_return_to_start,illegal_write_i1,illegal_write_l1,illegal_write_l2,illegal_write_e,illegal_write_g,illegal_write_a,illegal_write_l3,illegal_write_us,illegal_write_i2,illegal_write_n,illegal_write_p,illegal_write_u,illegal_write_t,halt_accept,halt_illegal}

#S = {a,b}
#G = {_,a,b,c,X,S,i,l,e,g,n,p,u,t}
#q0 = start
#B = _
#F = {halt_accept,halt_illegal}
#N = 3


start a__ a__ r** scan_a
start b__ b__ *** illegal_start
start ___ ___ *** illegal_start


scan_a a__ a__ r** scan_a
scan_a b__ b__ *** copy_b
scan_a ___ ___ l** illegal_start


copy_b b__ bb_ rr* copy_b
copy_b ___ ___ l** rewind0_trailing
copy_b a__ a__ *** illegal_start


rewind0_trailing ___ ___ l** rewind0_trailing
rewind0_trailing a__ a__ l** rewind0_left
rewind0_trailing b__ b__ l** rewind0_left
rewind0_trailing X__ X__ l** rewind0_left
rewind0_left a__ a__ l** rewind0_left
rewind0_left b__ b__ l** rewind0_left
rewind0_left X__ X__ l** rewind0_left
rewind0_left ___ ___ r** rewind0_to_start
rewind0_to_start a__ a__ *** rewind1_trailing
rewind0_to_start b__ b__ *** rewind1_trailing
rewind0_to_start X__ X__ *** rewind1_trailing
rewind0_to_start ___ ___ *** rewind1_trailing


rewind1_trailing *__ *__ *l* rewind1_trailing
rewind1_trailing *b_ *b_ *l* rewind1_left
rewind1_left *b_ *b_ *l* rewind1_left
rewind1_left *__ *__ *r* rewind1_to_start
rewind1_to_start *__ *__ *r* rewind1_to_start
rewind1_to_start *b_ *b_ *** find_a


find_a ab_ Xb_ r** emit_loop
find_a Xb_ Xb_ r** find_a
find_a bb_ bb_ l** cleanup_move_to_start
find_a ___ ___ l** cleanup_move_to_start


emit_loop *b_ *bc *rr emit_loop
emit_loop _b_ _bc *rr emit_loop
emit_loop *__ *__ *** reset_t1_trail
emit_loop ___ ___ *** reset_t1_trail


reset_t1_trail *__ *__ *l* reset_t1_trail
reset_t1_trail ___ ___ *l* reset_t1_trail
reset_t1_trail *b_ *b_ *l* reset_t1_left
reset_t1_trail _b_ _b_ *l* reset_t1_left
reset_t1_left *b_ *b_ *l* reset_t1_left
reset_t1_left _b_ _b_ *l* reset_t1_left
reset_t1_left *__ *__ *r* reset_t1_to_start
reset_t1_left ___ ___ *r* reset_t1_to_start
reset_t1_to_start *__ *__ *r* reset_t1_to_start
reset_t1_to_start ___ ___ *r* reset_t1_to_start
reset_t1_to_start *b_ *b_ *** reset_t0_trail
reset_t1_to_start _b_ _b_ *** reset_t0_trail

reset_t0_trail ___ ___ l** reset_t0_trail
reset_t0_trail ab_ ab_ l** reset_t0_left
reset_t0_trail Xb_ Xb_ l** reset_t0_left
reset_t0_trail bb_ bb_ l** reset_t0_left
reset_t0_left ab_ ab_ l** reset_t0_left
reset_t0_left Xb_ Xb_ l** reset_t0_left
reset_t0_left bb_ bb_ l** reset_t0_left
reset_t0_left _b_ _b_ r** reset_t0_to_start
reset_t0_left ___ ___ r** reset_t0_to_start
reset_t0_to_start ab_ ab_ *** find_a
reset_t0_to_start Xb_ Xb_ *** find_a
reset_t0_to_start bb_ bb_ *** find_a
reset_t0_to_start _b_ _b_ *** find_a
reset_t0_to_start ___ ___ r** find_a


cleanup_move_to_start bb_ bb_ l** cleanup_move_to_start
cleanup_move_to_start Xb_ Xb_ l** cleanup_move_to_start
cleanup_move_to_start ab_ ab_ l** cleanup_move_to_start
cleanup_move_to_start ___ ___ r** cleanup_mark_start
cleanup_move_to_start _b_ _b_ r** cleanup_mark_start
cleanup_mark_start ab_ Sb_ r** cleanup_clear_rest
cleanup_mark_start Xb_ Sb_ r** cleanup_clear_rest
cleanup_mark_start bb_ Sb_ r** cleanup_clear_rest
cleanup_clear_rest ab_ _b_ r** cleanup_clear_rest
cleanup_clear_rest Xb_ _b_ r** cleanup_clear_rest
cleanup_clear_rest bb_ _b_ r** cleanup_clear_rest
cleanup_clear_rest _b_ _b_ l** cleanup_return_to_start
cleanup_clear_rest ___ ___ l** cleanup_return_to_start
cleanup_return_to_start _b_ _b_ l** cleanup_return_to_start
cleanup_return_to_start Sb_ Sb_ *** prep_t2_trail


prep_t2_trail Sb_ Sb_ **l prep_t2_trail
prep_t2_trail Sbc Sbc **l prep_t2_left
prep_t2_left Sbc Sbc **l prep_t2_left
prep_t2_left Sb_ Sb_ **r prep_t2_to_start
prep_t2_to_start Sb_ Sb_ **r prep_t2_to_start
prep_t2_to_start Sbc Sbc *** copy_result

copy_result Sbc cbc r*r copy_result
copy_result _bc cbc r*r copy_result
copy_result _b_ _b_ *** halt_accept
copy_result Sb_ Sb_ *** halt_accept

illegal_start a__ a__ l** illegal_start
illegal_start b__ b__ l** illegal_start
illegal_start X__ X__ l** illegal_start
illegal_start ___ ___ r** illegal_mark_start
illegal_mark_start a__ S__ r** illegal_clear_rest
illegal_mark_start b__ S__ r** illegal_clear_rest
illegal_mark_start X__ S__ r** illegal_clear_rest
illegal_mark_start ___ S__ r** illegal_clear_rest
illegal_clear_rest a__ ___ r** illegal_clear_rest
illegal_clear_rest b__ ___ r** illegal_clear_rest
illegal_clear_rest X__ ___ r** illegal_clear_rest
illegal_clear_rest ___ ___ l** illegal_return_to_start
illegal_return_to_start ___ ___ l** illegal_return_to_start
illegal_return_to_start S__ S__ *** illegal_write_i1
illegal_write_i1 S__ i__ r** illegal_write_l1
illegal_write_l1 ___ l__ r** illegal_write_l2
illegal_write_l2 ___ l__ r** illegal_write_e
illegal_write_e ___ e__ r** illegal_write_g
illegal_write_g ___ g__ r** illegal_write_a
illegal_write_a ___ a__ r** illegal_write_l3
illegal_write_l3 ___ l__ r** illegal_write_us
illegal_write_us ___ ___ r** illegal_write_i2
illegal_write_i2 ___ i__ r** illegal_write_n
illegal_write_n ___ n__ r** illegal_write_p
illegal_write_p ___ p__ r** illegal_write_u
illegal_write_u ___ u__ r** illegal_write_t
illegal_write_t ___ t__ *** halt_illegal
