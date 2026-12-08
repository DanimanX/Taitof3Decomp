/* ROM 0x07388A: one-shot spawner gate: when the byte at A5-0x34EF is zero it
 * sets A4+0x71 and runs the 0x4F sprite-slot command 0x0B57D2; otherwise, when
 * A4+0x71 is clear, it steps the two animation slots A4+0x2B0 / A4+0x2BC
 * towards the targets at A4+0x140 / A4+0x150 using the 5-entry long table at
 * 0x0738F6, through 0x049E74. A4+0x14E / A4+0x15E hold the slot state index. */
#include "gl_auto.h"

int Gl_07388A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, d0, d1;
    uint16_t ip;

    /* 0x07388A tst.b -$34ef(a5) ; 0x07388E bne.b $738a2 */
    if (rd8(m, a5 - 0x34EFu) != 0u)
        goto L738A2;

    /* 0x073890 st.b $71(a4) ; 0x073894 move.w #$4f,-(a7) */
    wr8(m, a4 + 0x0071u, 0xFFu);
    push_word(m, r, 0x004Fu);
    /* 0x073898 jsr $b57d2.l */
    push_long(m, r, 0x07389Eu);
    Gl_0B57D2(m, r);
    /* 0x07389E addq.l #$2,a7 ; 0x0738A0 rts */
    r->a[7] += 2u;
    r->a[7] = sp + 4u;
    return 0;

L738A2:
    /* 0x0738A2 tst.b $71(a4) ; 0x0738A6 bne.b $738f4 */
    if (rd8(m, a4 + 0x0071u) != 0u)
        goto L738F4;

    /* 0x0738A8 move.w $14e(a4),d0 ; 0x0738AC subi.w #$a,d0 ; 0x0738B0 bmi */
    ip = (uint16_t)(rd16(m, a4 + 0x014Eu) - 0x000Au);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ip;
    if ((ip & 0x8000u) != 0u)
        goto L738CE;

    /* 0x0738B2 add.w d0,d0 ; 0x0738B4 lea.l $738f6(pc,d0.w*4),a0 */
    ip = (uint16_t)(ip + ip);
    d0 = r->d[0];
    a0 = 0x0738F6u + (uint32_t)ip * 4u;
    /* 0x0738B8 nop ; 0x0738BA movem.l $140(a4),d0-d1 */
    d0 = rd32(m, a4 + 0x0140u);
    d1 = rd32(m, a4 + 0x0144u);
    /* 0x0738C0 sub.l (a0)+,d0 ; 0x0738C2 sub.l (a0),d1 */
    d0 = d0 - rd32(m, a0);
    a0 += 4u;
    d1 = d1 - rd32(m, a0);
    r->d[0] = d0;
    r->d[1] = d1;
    /* 0x0738C4 lea.l $2b0(a4),a3 ; 0x0738C8 jsr $49e74.l */
    r->a[3] = a4 + 0x02B0u;
    r->a[0] = a0;
    return -1;                                     /* 0x049E74 not translated */

L738CE:
    /* 0x0738CE move.w $15e(a4),d0 ; 0x0738D2 subi.w #$a,d0 ; 0x0738D6 bmi */
    ip = (uint16_t)(rd16(m, a4 + 0x015Eu) - 0x000Au);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ip;
    if ((ip & 0x8000u) != 0u)
        goto L738F4;

    /* 0x0738D8 add.w d0,d0 ; 0x0738DA lea.l $738f6(pc,d0.w*4),a0 */
    ip = (uint16_t)(ip + ip);
    a0 = 0x0738F6u + (uint32_t)ip * 4u;
    /* 0x0738DE nop ; 0x0738E0 movem.l $150(a4),d0-d1 */
    d0 = rd32(m, a4 + 0x0150u);
    d1 = rd32(m, a4 + 0x0154u);
    /* 0x0738E6 add.l (a0)+,d0 ; 0x0738E8 sub.l (a0),d1 */
    d0 = d0 + rd32(m, a0);
    a0 += 4u;
    d1 = d1 - rd32(m, a0);
    r->d[0] = d0;
    r->d[1] = d1;
    /* 0x0738EA lea.l $2bc(a4),a3 ; 0x0738EE jmp $49e74.l */
    r->a[3] = a4 + 0x02BCu;
    r->a[0] = a0;
    return -1;                                     /* 0x049E74 not translated */

L738F4:
    /* 0x0738F4 rts */
    r->a[7] = sp + 4u;
    return 0;
}
