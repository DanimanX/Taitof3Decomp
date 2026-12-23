fn_017ED4,gap_017ED4_fin (Kk_017ED4): 0x017F7E: it stops before the jsr $66de that waits, or inside it before the yield, so the C had to stop there too; replaced by the gap_FUNC_q* captures (same starts, exit 000A86).
seg_017EB8,seg_017F38 (Kk_017EB8): 0x006906: it stops before the jsr $66de that waits, or inside it before the yield, so the C had to stop there too; replaced by the gap_FUNC_y* captures (same starts, exit 000A86).
fn_017D1C,gap_017D1C_g1 (Kk_017D1C): 0x017E00: it stops before the jsr $66de that waits, or inside it before the yield, so the C had to stop there too; replaced by the gap_FUNC_q* captures (same starts, exit 000A86).
fn_00D71C,gap_00D71C_b (Kk_00D71C): 0x00D87E: it stops before the jsr $66de that waits, or inside it before the yield, so the C had to stop there too; replaced by the gap_FUNC_q* captures (same starts, exit 000A86).
fn_01487E,gap_01487E_zx (Kk_01487E): 0x01497A: it stops before the jsr $66de that waits; replaced by the gap_FUNC_q* captures (same starts, exit 000A86).
fn_016124,gap_016124_sxa,gap_016124_zx (Kk_016124): 0x0161C2: it stops before the jsr $66de that waits; replaced by the gap_FUNC_q* captures (same starts, exit 000A86).
gap_011CF0_k0,gap_011CF0_zp (Kk_011CF0): 0x005B04: it stops AT the jmp (a0) instead of at its target; replaced by the gap_FUNC_j* captures (same starts, the targets as exits).
gap_01551A_h1,gap_01551A_zp (Kk_01551A): 0x005B04: it stops AT the jmp (a0) instead of at its target; replaced by the gap_FUNC_j* captures (same starts, the targets as exits).
gap_015536_h1,gap_015536_zp (Kk_015536): 0x005B04: it stops AT the jmp (a0) instead of at its target; replaced by the gap_FUNC_j* captures (same starts, the targets as exits).
gap_016B34_t38,gap_016B34_t39,gap_016B34_t3a,gap_016B34_t3b,gap_016B34_t3c (Kk_016B34): 0x017E00, before the jsr $66de of 017D1C; replaced by gap_016B34_q38..q3c (same starts, exit 000A86).
gap_012E74_h0 (Kk_012E74): 0x00609A: it stops AT the jmp (a0) instead of at its target; replaced by the gap_FUNC_j* captures (same starts, the targets as exits).
gap_0060C0_ovf,gap_0060C0_ent (Kk_0060C0): 0x0060FA: it stops AT the jmp (a0) instead of at its target; replaced by the gap_FUNC_j* captures (same starts, the targets as exits).
gap_012AD0_g0 (Kk_012AD0): 0x005BE8: it stops AT the jmp (a0) instead of at its target; replaced by the gap_FUNC_j* captures (same starts, the targets as exits).
fn_0167C6 (Kk_0167C6): 0x006902: it stops before the jsr $66de that waits; replaced by the gap_FUNC_q* captures (same starts, exit 000A86).
fn_013F2C,gap_013F2C_g1 (Kk_013F2C): 0x005D06: it stops before the jsr $66de that waits; replaced by the gap_FUNC_q* captures (same starts, exit 000A86).
gap_0244AC_ent (Kk_0244AC, was never registered): 0x0244E0: it stops AT the rts; replaced by gap_0244AC_rent (same starts, exits after the rts).
gap_016CE0_g0,gap_016CE0_ent (Kk_016CE0): 0x005A0C: it stops AT the jmp (a0) instead of at its target; replaced by the gap_FUNC_j* captures (same starts, the targets as exits).
gap_016C6C_ent (Kk_016C6C): 0x005944: it stops AT the jmp (a0) instead of at its target; replaced by the gap_FUNC_j* captures (same starts, the targets as exits).
gap_0154FE_g0 (Kk_0154FE): 0x005B04: it stops AT the jmp (a0) instead of at its target; replaced by the gap_FUNC_j* captures (same starts, the targets as exits).
gap_01A240_g0 (Kk_01A240): 0x005B04: it stops AT the jmp (a0) instead of at its target; replaced by the gap_FUNC_j* captures (same starts, the targets as exits).
gap_01A25C_g0 (Kk_01A25C): 0x005B04: it stops AT the jmp (a0) instead of at its target; replaced by the gap_FUNC_j* captures (same starts, the targets as exits).
gap_005B7A_y3two,gap_015666_g0 (Kk_005B7A): 0x005BE8: it stops AT the jmp (a0) instead of at its target; replaced by the gap_FUNC_j* captures (same starts, the targets as exits).
fn_031180 (Kk_031180): 0x0310EA / 0x0310F6: it stops AT the rts, but the callers take it as done; replaced by gap_031180_r*.
gap_01B076_sg (Kk_01B076, was never registered): 0x005D1A: it stops AT the jmp (a0) instead of at its target; replaced by gap_01B076_jsg (same start).
fn_0109FE,gap_0109FE_g1 (Kk_0109FE): 0x005D06: it stops before the jsr $66de that waits; replaced by the gap_FUNC_q*/e* captures (same starts, exit 000A86).
fn_01869C (Kk_01869C): 0x005D06: it stops before the jsr $66de that waits; replaced by the gap_FUNC_q*/e* captures (same starts, exit 000A86).
gap_0244AC_back (Kk_0244AC): 0x0244E0: it stops AT the rts instead of after it; replaced by the gap_FUNC_r* captures (same starts, exit = the return address).
seg_000CC2 (Kk_000CC2): 0x000CB8: it stops AT the rts instead of after it; replaced by the gap_FUNC_r* captures (same starts, exit = the return address).
seg_000CDA (Kk_000CDA): 0x000CB8: it stops AT the rts instead of after it; replaced by the gap_FUNC_r* captures (same starts, exit = the return address).
seg_00508C (Kk_00508C): 0x005224: it stops AT the rts instead of after it; replaced by the gap_FUNC_r* captures (same starts, exit = the return address).
seg_040DD6 (Kk_040DAC): 0x040DDC: it stops AT the rts instead of after it; replaced by the gap_FUNC_r* captures (same starts, exit = the return address).
fn_007EE4 (Kk_007EE4): 0x007EB4: it stops AT the rts instead of after it; replaced by the gap_FUNC_r* captures (same starts, exit = the return address).
fn_0108A2,gap_0108A2_g1,gap_0108A2_zp,gap_01076A_zs (Kk_0108A2): 0x005D06: it stops before the jsr $66de that waits; replaced by the gap_0108A2_q* captures and gap_01076A_qzs (same starts, exit 000A86).
