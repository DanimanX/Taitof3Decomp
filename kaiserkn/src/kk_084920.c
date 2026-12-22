#include "kk_auto.h"

/* ROM 0x084920: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_084920(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00084920u: goto L084920;
    case 0x00084948u: goto L084948;
    case 0x0008494Au: goto L08494A;
    case 0x00084950u: goto L084950;
    case 0x0008496Au: goto L08496A;
    case 0x00084976u: goto L084976;
    case 0x00084978u: goto L084978;
    case 0x00084992u: goto L084992;
    case 0x000849ACu: goto L0849AC;
    case 0x000849C6u: goto L0849C6;
    case 0x000849E0u: goto L0849E0;
    case 0x000849FAu: goto L0849FA;
    default: return -1;
    }
L084920:
    /* 0x084920 move.w (a2), d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2]));
    /* 0x084922 move.w $5c4(a16, d1.w), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0x00084EE8u + (uint32_t)(int16_t)r->d[1] * 1u));
    /* 0x084928 move.w #$152, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(0x152u);
    /* 0x08492C sub.w -$7ec4(a5), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[5] - 0x7EC4u));
    /* 0x084930 move.w $8(a2), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2] + 0x8u));
    /* 0x084934 sub.w -$7ecc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7ECCu));
    /* 0x084938 move.l #$fffe, d4 */ r->d[4] = 0xFFFEu;
    /* 0x08493E move.w #$320, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x320u);
    /* 0x084942 jsr $3e3c.l */ push_long(m, r, 0x00084948u); r->pc = 0x3E3Cu; return 0;
L084948:
    /* 0x084948 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L08494A:
    /* 0x08494A tst.w $14(a2) */ take = rd16(m, r->a[2] + 0x14u) == 0u;
    /* 0x08494E beq.b $84978 */ if (take) goto L084978;
L084950:
    /* 0x084950 move.w #$3880, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x3880u);
    /* 0x084954 moveq #$1f, d1 */ r->d[1] = 0x1Fu;
    /* 0x084956 move.w $14(a2), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2] + 0x14u));
    /* 0x08495A lea.l $84aa4.l, a0 */ r->a[0] = 0x00084AA4u;
    /* 0x084960 lea.l $18(a2), a1 */ r->a[1] = r->a[2] + 0x18u;
    /* 0x084964 jsr $2a060.l */ push_long(m, r, 0x0008496Au); r->pc = 0x0002A060u; return 0;
L08496A:
    /* 0x08496A subq.w #$2, $14(a2) */ wr16(m, r->a[2] + 0x14u, rd16(m, r->a[2] + 0x14u) - 0x2u);
    /* 0x08496E cmpi.w #$80, $14(a2) */ take = rd16(m, r->a[2] + 0x14u) < 0x80u;
    /* 0x084974 bcs.b $84978 */ if (take) goto L084978;
L084976:
    /* 0x084976 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L084978:
    /* 0x084978 move.w #$3900, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x3900u);
    /* 0x08497C moveq #$1f, d1 */ r->d[1] = 0x1Fu;
    /* 0x08497E move.w $16(a2), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2] + 0x16u));
    /* 0x084982 lea.l $84ae4.l, a0 */ r->a[0] = 0x00084AE4u;
    /* 0x084988 lea.l $98(a2), a1 */ r->a[1] = r->a[2] + 0x98u;
    /* 0x08498C jsr $2a060.l */ push_long(m, r, 0x00084992u); r->pc = 0x0002A060u; return 0;
L084992:
    /* 0x084992 move.w #$3980, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x3980u);
    /* 0x084996 moveq #$1f, d1 */ r->d[1] = 0x1Fu;
    /* 0x084998 move.w $16(a2), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2] + 0x16u));
    /* 0x08499C lea.l $84aa4.l, a0 */ r->a[0] = 0x00084AA4u;
    /* 0x0849A2 lea.l $118(a2), a1 */ r->a[1] = r->a[2] + 0x118u;
    /* 0x0849A6 jsr $2a060.l */ push_long(m, r, 0x000849ACu); r->pc = 0x0002A060u; return 0;
L0849AC:
    /* 0x0849AC move.w #$4800, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x4800u);
    /* 0x0849B0 moveq #$1f, d1 */ r->d[1] = 0x1Fu;
    /* 0x0849B2 move.w $16(a2), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2] + 0x16u));
    /* 0x0849B6 lea.l $84b24.l, a0 */ r->a[0] = 0x00084B24u;
    /* 0x0849BC lea.l $198(a2), a1 */ r->a[1] = r->a[2] + 0x198u;
    /* 0x0849C0 jsr $2a060.l */ push_long(m, r, 0x000849C6u); r->pc = 0x0002A060u; return 0;
L0849C6:
    /* 0x0849C6 move.w #$6c00, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x6C00u);
    /* 0x0849CA moveq #$1f, d1 */ r->d[1] = 0x1Fu;
    /* 0x0849CC move.w $16(a2), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2] + 0x16u));
    /* 0x0849D0 lea.l $84b24.l, a0 */ r->a[0] = 0x00084B24u;
    /* 0x0849D6 lea.l $198(a2), a1 */ r->a[1] = r->a[2] + 0x198u;
    /* 0x0849DA jsr $2a060.l */ push_long(m, r, 0x000849E0u); r->pc = 0x0002A060u; return 0;
L0849E0:
    /* 0x0849E0 move.w #$7c80, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x7C80u);
    /* 0x0849E4 moveq #$1f, d1 */ r->d[1] = 0x1Fu;
    /* 0x0849E6 move.w $16(a2), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2] + 0x16u));
    /* 0x0849EA lea.l $84b64.l, a0 */ r->a[0] = 0x00084B64u;
    /* 0x0849F0 lea.l $218(a2), a1 */ r->a[1] = r->a[2] + 0x218u;
    /* 0x0849F4 jsr $2a060.l */ push_long(m, r, 0x000849FAu); r->pc = 0x0002A060u; return 0;
L0849FA:
    /* 0x0849FA subq.w #$3, $16(a2) */ wr16(m, r->a[2] + 0x16u, rd16(m, r->a[2] + 0x16u) - 0x3u);
    /* 0x0849FE rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
