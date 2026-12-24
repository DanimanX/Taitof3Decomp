/* ROM 0x0552D6: Background animation task; polls flag byte 0x631A(A5), yields via 0x000A86, cycles through handler table at 0x05533E. */
/* DATA 0x05533E-0x055381: three lists of handlers, each ended by 0 (0x05533E, 0x055352, 0x055376), read at 0x055310 and 0x05532A */
#include "kk_auto.h"

/* ROM 0x000CFE: deactivate current task slot and exit to scheduler at 0x000A92. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = rd32(m, 0x0040E162u);                            /* 0x000CFE movea.l $40e162.l,a6 */
    wr16(m, a6 - 2u, 0u);                                          /* 0x000D04 clr.w -$2(a6) */
    r->a[6] = a6;
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
}

/* ROM 0x0551F4: DMA copy table entry via Kk_0028AA. */
static int sKk_0551F4(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x9180001Fu;                                         /* 0x0551F4 move.l #$9180001f,d0 */
    r->d[1] = 0x13030020u;                                         /* 0x0551FA move.l #$13030020,d1 */
    r->a[0] = 0x000A2F80u + 0x0300u;                               /* 0x055200..0x055206 lea.l $a2f80.l,a0 ; adda.w #$300,a0 */
    push_long(m, r, 0x00055210u);                                  /* 0x05520A jsr $28aa.l */
    if (Kk_0028AA(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x055210 rts */
    return 0;
}

static int sKk_dispatch_055318(const f3mem_t *m, f3regs_t *r, uint32_t target)
{
    switch (target) {
    case 0x000550E6u: return Kk_0550E6(m, r);
    case 0x000551F4u: return sKk_0551F4(m, r);
    case 0x0005517Cu: return Kk_05517C(m, r);
    case 0x0005519Au: return Kk_05519A(m, r);
    case 0x0005515Eu: return Kk_05515E(m, r);
    case 0x00055140u: return Kk_055140(m, r);
    case 0x00055104u: return Kk_055104(m, r);
    case 0x00055122u: return Kk_055122(m, r);
    case 0x000551B8u: return Kk_0551B8(m, r);
    case 0x000551D6u: return Kk_0551D6(m, r);
    default: return -1;
    }
}

int Kk_0552D6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w, d2w;
    uint32_t target;

    switch (r->pc) {
    case 0x055310u: goto L_055310;
    case 0x000552D6u: goto L_0552D6;
    case 0x000552DEu: goto L_0552DE;
    case 0x00055304u: goto L_055304;
    case 0x00055326u: goto L_055326;
    default: return -1;
    }

L_0552D6:
    push_word(m, r, 1u);                                           /* 0x0552D6 move.w #$1,-(a7) */
    push_long(m, r, 0x000552DEu);                                  /* 0x0552DA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_0552DE:
    r->a[7] += 2u;                                                 /* 0x0552DE addq.l #$2,a7 */
    if ((rd8(m, r->a[5] + 0x631Au) & 0x01u) != 0u) {               /* 0x0552E0..0x0552E6 btst.b #$0,$631a(a5) ; bne.w $552d2 */
        push_long(m, r, 0x000552D6u);                              /* 0x0552D2 jsr $cfe.w */
        return sKk_000CFE(m, r);
    }
    if ((rd8(m, r->a[5] + 0x631Au) & 0x02u) == 0u) {               /* 0x0552EA..0x0552F0 btst.b #$1,$631a(a5) ; beq.w $552d6 */
        goto L_0552D6;
    }
    r->a[0] = 0x0005533Eu;                                         /* 0x0552F4 lea.l $5533e(pc),a0 */
    r->d[0] &= 0xFFFF0000u;                                        /* 0x0552F8 clr.w d0 */
    r->d[1] &= 0xFFFF0000u;                                        /* 0x0552FA clr.w d1 */
    r->d[2] = set_word(r->d[2], 0x0008u);                          /* 0x0552FC move.w #$8,d2 */
    goto L_055310;                                                 /* 0x055300 bra.w $55310 */

L_055304:                                                          /* a third list: nothing in the ROM refers to 0x055304 */
    r->a[0] = 0x00055352u;                                         /* 0x055304 lea.l $55352(pc),a0 */
    r->d[0] = set_word(r->d[0], 0u);                               /* 0x055308 clr.w d0 */
    r->d[1] = set_word(r->d[1], 0u);                               /* 0x05530A clr.w d1 */
    r->d[2] = set_word(r->d[2], 0x00E8u);                          /* 0x05530C move.w #$e8,d2 */

L_055310:
    target = rd32(m, (uint32_t)((int32_t)r->a[0] + (int16_t)(r->d[0] & 0xFFFFu))); /* 0x055310 movea.l (a0,d0.w),a1 */
    r->a[1] = target;
    push_long(m, r, r->a[0]);                                      /* 0x055314 movem.l d0-d2/a0,-(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x0005531Au);                                  /* 0x055318 jsr (a1) */
    if (sKk_dispatch_055318(m, r, target) != 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x05531A movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    push_word(m, r, 1u);                                           /* 0x05531E move.w #$1,-(a7) */
    push_long(m, r, 0x00055326u);                                  /* 0x055322 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_055326:
    r->a[7] += 2u;                                                 /* 0x055326 addq.l #$2,a7 */
    d0w = (uint16_t)((r->d[0] & 0xFFFFu) + 4u);                    /* 0x055328 addq.w #$4,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (rd32(m, (uint32_t)((int32_t)r->a[0] + (int16_t)d0w)) == 0u) { /* 0x05532A..0x05532E tst.l (a0,d0.w) ; bne.b $55332 */
        r->d[0] &= 0xFFFF0000u;                                    /* 0x055330 clr.w d0 */
    }
    d1w = (uint16_t)((r->d[1] & 0xFFFFu) + 1u);                    /* 0x055332 addq.w #$1,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d2w = (uint16_t)(r->d[2] & 0xFFFFu);                           /* 0x055334 cmp.w d2,d1 */
    if (d1w != d2w) {                                              /* 0x055336 bne.w $55310 */
        goto L_055310;
    }
    push_long(m, r, 0x0005533Eu);                                  /* 0x05533A jsr $cfe.w */
    return sKk_000CFE(m, r);
}
