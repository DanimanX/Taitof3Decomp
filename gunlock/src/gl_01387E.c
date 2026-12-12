/* ROM 0x01387E: Set round intro palettes and initialize the two tilemaps across task yields. */
#include "gl_auto.h"

/* ROM 0x09A65E: Clear the eight round intro slots. */
static void clear_intro_slots(const f3mem_t *m, f3regs_t *r)
{
    /* 0x09A65E..0x09A66C clear eight longwords */
    r->d[0] = 0;
    r->d[1] = 0xFFFFu;
    r->a[0] = r->a[5] + 0x68E6u;
    for (unsigned i = 0; i < 8; ++i) {
        wr32(m, r->a[0], 0);
        r->a[0] += 4u;
    }
    r->a[7] += 4u;
}

/* 0x013886..0x013942: inlined here to continue at 0x013882 after the local RTS. */
int Gl_01387E(const f3mem_t *m, f3regs_t *r)
{
    /* Resume at a saved task PC or object update callback. */
    if (r->pc == 0x013904u) goto L013904;
    if (r->pc == 0x013928u) goto L013928;
    if (r->pc == 0x013964u) goto L013964;

    /* 0x01387E jsr $13886(pc) */
    push_long(m, r, 0x013882u);
    goto L013886;
L013882:
    /* 0x013882 bra.w $13944 */
    goto L013944;
L013886:
    /* 0x013886 move.w #$1, -$5cee(a5) */
    wr16(m, r->a[5] - 0x5CEEu, 0x1u);
    /* 0x01388C clr.w -$5ce4(a5) */
    wr16(m, r->a[5] - 0x5CE4u, 0u);
    /* 0x013890 sf.b -$473e(a5) */
    wr8(m, r->a[5] - 0x473Eu, 0u);
    /* 0x013894 jsr $9a65e.l */
    push_long(m, r, 0x01389Au);
    clear_intro_slots(m, r);
    /* 0x01389A jsr $1349a.l */
    push_long(m, r, 0x0138A0u);
    if (Gl_01349A(m, r) < 0) return -1;
    /* 0x0138A0 move.w #$500b, -$7f18(a5) */
    wr16(m, r->a[5] - 0x7F18u, 0x500Bu);
    /* 0x0138A6 move.w #$9008, -$7f1c(a5) */
    wr16(m, r->a[5] - 0x7F1Cu, 0x9008u);
    /* 0x0138AC move.w #$5005, -$7f1a(a5) */
    wr16(m, r->a[5] - 0x7F1Au, 0x5005u);
    /* 0x0138B2 move.w #$5002, -$7f1e(a5) */
    wr16(m, r->a[5] - 0x7F1Eu, 0x5002u);
    /* 0x0138B8 move.w #$34ae, -$7f20(a5) */
    wr16(m, r->a[5] - 0x7F20u, 0x34AEu);
    /* 0x0138BE move.b #$f, -$5ccc(a5) */
    wr8(m, r->a[5] - 0x5CCCu, 0xFu);
    /* 0x0138C4 move.b #$2d, -$5cca(a5) */
    wr8(m, r->a[5] - 0x5CCAu, 0x2Du);
    /* 0x0138CA move.b #$2d, -$5cc8(a5) */
    wr8(m, r->a[5] - 0x5CC8u, 0x2Du);
    /* 0x0138D0 sf.b -$5cd0(a5) */
    wr8(m, r->a[5] - 0x5CD0u, 0u);
    /* 0x0138D4 moveq #$1e, d1 */
    r->d[1] = 0x1Eu;
    /* 0x0138D6 move.w #$2184, d0 */
    r->d[0] = set_word(r->d[0], 0x2184u);
    /* 0x0138DA lea.l $1355a(pc), a0 */
    r->a[0] = 0x1355Au;
    /* 0x0138DE jsr $2c50.w */
    push_long(m, r, 0x0138E2u);
    if (Gl_002C50(m, r) < 0) return -1;
    /* 0x0138E2 move.w #$2204, d0 */
    r->d[0] = set_word(r->d[0], 0x2204u);
    /* 0x0138E6 lea.l $13598(pc), a0 */
    r->a[0] = 0x13598u;
    /* 0x0138EA jsr $2c50.w */
    push_long(m, r, 0x0138EEu);
    if (Gl_002C50(m, r) < 0) return -1;
    /* 0x0138EE move.w #$2284, d0 */
    r->d[0] = set_word(r->d[0], 0x2284u);
    /* 0x0138F2 lea.l $135d6(pc), a0 */
    r->a[0] = 0x135D6u;
    /* 0x0138F6 jsr $2c50.w */
    push_long(m, r, 0x0138FAu);
    if (Gl_002C50(m, r) < 0) return -1;
    /* 0x0138FA move.w #$1, -(a7) */
    push_word(m, r, 0x1u);
    /* 0x0138FE jsr $14f2.l */
    push_long(m, r, 0x013904u);
    if (Gl_0014F2(m, r) < 0) return -1;
    if (r->pc != 0x013904u) return 0;
L013904:
    /* 0x013904 addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
    /* 0x013906 move.w #$2304, d0 */
    r->d[0] = set_word(r->d[0], 0x2304u);
    /* 0x01390A lea.l $13614(pc), a0 */
    r->a[0] = 0x13614u;
    /* 0x01390E jsr $2c50.w */
    push_long(m, r, 0x013912u);
    if (Gl_002C50(m, r) < 0) return -1;
    /* 0x013912 move.w #$2404, d0 */
    r->d[0] = set_word(r->d[0], 0x2404u);
    /* 0x013916 lea.l $13652(pc), a0 */
    r->a[0] = 0x13652u;
    /* 0x01391A jsr $2c50.w */
    push_long(m, r, 0x01391Eu);
    if (Gl_002C50(m, r) < 0) return -1;
    /* 0x01391E move.w #$1, -(a7) */
    push_word(m, r, 0x1u);
    /* 0x013922 jsr $14f2.l */
    push_long(m, r, 0x013928u);
    if (Gl_0014F2(m, r) < 0) return -1;
    if (r->pc != 0x013928u) return 0;
L013928:
    /* 0x013928 addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
    /* 0x01392A move.w #$1, -$4740(a5) */
    wr16(m, r->a[5] - 0x4740u, 0x1u);
    /* 0x013930 move.l #$1036c, -(a7) */
    push_long(m, r, 0x1036Cu);
    /* 0x013936 move.w #$1, -(a7) */
    push_word(m, r, 0x1u);
    /* 0x01393A jsr $16aa.l */
    push_long(m, r, 0x013940u);
    if (Gl_0016AA(m, r) < 0) return -1;
    /* 0x013940 addq.l #$6, a7 */
    r->a[7] = r->a[7] + 0x6u;
    /* 0x013942 rts */
    r->a[7] += 4u;
    goto L013882;
L013944:
    /* 0x013944 moveq #$1e, d1 */
    r->d[1] = 0x1Eu;
    /* 0x013946 move.w #$2104, d0 */
    r->d[0] = set_word(r->d[0], 0x2104u);
    /* 0x01394A lea.l $136ce(pc), a0 */
    r->a[0] = 0x136CEu;
    /* 0x01394E jsr $2c50.w */
    push_long(m, r, 0x013952u);
    if (Gl_002C50(m, r) < 0) return -1;
    /* 0x013952 move.w #$2004, d0 */
    r->d[0] = set_word(r->d[0], 0x2004u);
    /* 0x013956 jsr $2c50.w */
    push_long(m, r, 0x01395Au);
    if (Gl_002C50(m, r) < 0) return -1;
    /* 0x01395A move.w #$1, -(a7) */
    push_word(m, r, 0x1u);
    /* 0x01395E jsr $14f2.l */
    push_long(m, r, 0x013964u);
    if (Gl_0014F2(m, r) < 0) return -1;
    if (r->pc != 0x013964u) return 0;
L013964:
    /* 0x013964 addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
    /* 0x013966 move.l #$1464a, -(a7) */
    push_long(m, r, 0x1464Au);
    /* 0x01396C move.w #$1, -(a7) */
    push_word(m, r, 0x1u);
    /* 0x013970 jsr $16aa.l */
    push_long(m, r, 0x013976u);
    if (Gl_0016AA(m, r) < 0) return -1;
    /* 0x013976 addq.l #$6, a7 */
    r->a[7] = r->a[7] + 0x6u;
    /* 0x013978 lea.l $610000.l, a3 */
    r->a[3] = 0x610000u;
    /* 0x01397E lea.l $14b2e(pc), a2 */
    r->a[2] = 0x14B2Eu;
    /* 0x013982 jsr $13090(pc) */
    push_long(m, r, 0x013986u);
    if (Gl_013090(m, r) < 0) return -1;
    /* 0x013986 lea.l $612000.l, a3 */
    r->a[3] = 0x612000u;
    /* 0x01398C lea.l $14d32(pc), a2 */
    r->a[2] = 0x14D32u;
    /* 0x013990 jsr $13090(pc) */
    push_long(m, r, 0x013994u);
    if (Gl_013090(m, r) < 0) return -1;
    /* 0x013994 move.w #$700b, -$7f18(a5) */
    wr16(m, r->a[5] - 0x7F18u, 0x700Bu);
    /* 0x01399A move.w #$b008, -$7f1c(a5) */
    wr16(m, r->a[5] - 0x7F1Cu, 0xB008u);
    /* 0x0139A0 move.w #$7005, -$7f1a(a5) */
    wr16(m, r->a[5] - 0x7F1Au, 0x7005u);
    /* 0x0139A6 move.w #$7002, -$7f1e(a5) */
    wr16(m, r->a[5] - 0x7F1Eu, 0x7002u);
    /* 0x0139AC jsr $13454.l */
    push_long(m, r, 0x0139B2u);
    if (Gl_013454(m, r) < 0) return -1;
    /* 0x0139B2 move.l #$0, -$3d20(a5) */
    wr32(m, r->a[5] - 0x3D20u, 0x0u);
    /* 0x0139BA move.l #$b700, -$3d1c(a5) */
    wr32(m, r->a[5] - 0x3D1Cu, 0xB700u);
    /* 0x0139C2 jsr $1327a(pc) */
    push_long(m, r, 0x0139C6u);
    if (Gl_01327A(m, r) < 0) return -1;
    /* 0x0139C6 clr.l -$3f24(a5) */
    wr32(m, r->a[5] - 0x3F24u, 0u);
    /* 0x0139CA clr.l -$4124(a5) */
    wr32(m, r->a[5] - 0x4124u, 0u);
    /* 0x0139CE clr.l -$4324(a5) */
    wr32(m, r->a[5] - 0x4324u, 0u);
    /* 0x0139D2 move.l #$1484a, -$4524(a5) */
    wr32(m, r->a[5] - 0x4524u, 0x1484Au);
    /* 0x0139DA move.l #$14600, -$4724(a5) */
    wr32(m, r->a[5] - 0x4724u, 0x14600u);
    /* 0x0139E2 clr.l -$4108(a5) */
    wr32(m, r->a[5] - 0x4108u, 0u);
    /* 0x0139E6 moveq #$1, d0 */
    r->d[0] = 0x1u;
    /* 0x0139E8 jsr $5a6e.l */
    push_long(m, r, 0x0139EEu);
    if (Gl_005A6E(m, r) < 0) return -1;
    /* 0x0139EE move.l #$3d68e, -(a7) */
    push_long(m, r, 0x3D68Eu);
    r->pc = 0x0139F4u;
    return 0;
}
