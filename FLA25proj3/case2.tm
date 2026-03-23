#Q = {start,check_len1,check_len1_decide,scan_even,scan_odd,end_even,rewind0_left,rewind0_to_start,rewind1_step_back,rewind1_left,rewind1_to_start,copy_back,clear_trail0,goto_start_left_blank,goto_start_left_data,to_output_true,out_true_seek_data,out_true_clear_left,out_true_write_t,out_true_r,out_true_u,out_true_e,to_output_false,out_false_seek_data,out_false_clear_left,out_false_write_f,out_false_a,out_false_l,out_false_s,out_false_e,halt_accept}

#S = {1}
#G = {_,1,t,r,u,e,f,a,l,s}
#q0 = start
#B = _
#F = {halt_accept}
#N = 2

start 1_ 1_ ** check_len1
start __ __ ** out_false_write_f

check_len1 1_ 1_ r* check_len1_decide
check_len1 __ __ ** out_false_write_f

check_len1_decide __ __ ** to_output_true
check_len1_decide 1_ 1_ l* scan_even

scan_even 1_ 1_ r* scan_odd
scan_even __ __ ** end_even

scan_odd 1_ 11 rr scan_even
scan_odd __ __ ** to_output_false

end_even __ __ l* rewind0_left

rewind0_left 1_ 1_ l* rewind0_left
rewind0_left __ __ r* rewind0_to_start

rewind0_to_start 1_ 1_ ** rewind1_step_back
rewind0_to_start __ __ ** rewind1_step_back

rewind1_step_back 1_ 1_ *l rewind1_left
rewind1_step_back __ __ *l rewind1_left

rewind1_left 11 11 *l rewind1_left
rewind1_left _1 _1 *l rewind1_left
rewind1_left 1_ 1_ *r rewind1_to_start
rewind1_left __ __ *r rewind1_to_start

rewind1_to_start __ __ *r rewind1_to_start
rewind1_to_start 1_ 1_ ** copy_back
rewind1_to_start 11 11 ** copy_back
rewind1_to_start _1 _1 ** copy_back

copy_back 11 1_ rr copy_back
copy_back _1 1_ rr copy_back
copy_back 1_ 1_ ** clear_trail0
copy_back __ __ ** clear_trail0

clear_trail0 1_ __ r* clear_trail0
clear_trail0 __ __ l* goto_start_left_blank

goto_start_left_blank __ __ l* goto_start_left_blank
goto_start_left_blank 1_ 1_ l* goto_start_left_data

goto_start_left_data 1_ 1_ l* goto_start_left_data
goto_start_left_data __ __ r* check_len1

to_output_true 1_ 1_ l* out_true_seek_data
to_output_true __ __ l* out_true_seek_data

out_true_seek_data __ __ l* out_true_seek_data
out_true_seek_data 1_ __ l* out_true_clear_left

out_true_clear_left 1_ __ l* out_true_clear_left
out_true_clear_left __ __ r* out_true_write_t

out_true_write_t __ t_ r* out_true_r
out_true_write_t 1_ t_ r* out_true_r
out_true_r __ r_ r* out_true_u
out_true_r 1_ r_ r* out_true_u
out_true_u __ u_ r* out_true_e
out_true_u 1_ u_ r* out_true_e
out_true_e __ e_ ** halt_accept
out_true_e 1_ e_ ** halt_accept

to_output_false 1_ 1_ l* out_false_seek_data
to_output_false __ __ l* out_false_seek_data

out_false_seek_data __ __ l* out_false_seek_data
out_false_seek_data 1_ __ l* out_false_clear_left

out_false_clear_left 1_ __ l* out_false_clear_left
out_false_clear_left __ __ r* out_false_write_f

out_false_write_f __ f_ r* out_false_a
out_false_write_f 1_ f_ r* out_false_a
out_false_a __ a_ r* out_false_l
out_false_a 1_ a_ r* out_false_l
out_false_l __ l_ r* out_false_s
out_false_l 1_ l_ r* out_false_s
out_false_s __ s_ r* out_false_e
out_false_s 1_ s_ r* out_false_e
out_false_e __ e_ ** halt_accept
out_false_e 1_ e_ ** halt_accept
