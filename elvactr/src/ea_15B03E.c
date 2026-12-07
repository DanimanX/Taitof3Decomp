/* ROM 0x15B03E: per-tick body of the object at A4. With phase +0x56 > 0 it
 * runs the on-screen gate 0x14F348 (which also arms the 0x3B96 handler, phase
 * 1 and the +0x34 script pointer when the object has left the screen box); with
 * +0x56 <= 0 it releases the A4+0x38 sound links (0x14FA3C), jumps through the
 * 0x15ADAE phase-0x141 handler table, arms +0x1C with the per-type handler from
 * the 0x15B07E table, sets +0x20 = A4+0x34, +0x44 = 0. Both paths finish in the
 * shared task tail 0x3AAC. */
#include "ea_auto.h"

static void s_14fa3c(const f3mem_t *m, f3regs_t *r);
static void s_14f41e(const f3mem_t *m, f3regs_t *r);

/* cmp2.w: signed window test against the bounds pair {lo.w, hi.w}; C (bcs) is
 * set when the value is outside them. The PC base of a cmp2 is the address of
 * its displacement word, i.e. the second extension word. */
static int s_oob(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);
    return (int16_t)v < lo || (int16_t)v > hi;
}

/* 0x15073C: release the record pointed to by A4+0xD6. D0-D2/A0-A1 are saved. */
static void s_15073c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = rd32(m, r->a[4] + 0x00D6u);      /* 0x150740 tst.l $d6(a4) */
    if (d0 != 0u) {
        r->a[0] = d0;                              /* 0x150748 movea.l $d6(a4),a0 */
        wr32(m, d0, 0u);                           /* 0x15074C clr.l (a0) */
    }
    r->a[7] += 4u;                                 /* 0x150752 rts */
}

/* 0x0A6954: hand the anim block at A4+4 back to the A5-0xAE8 free list. */
static void s_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t a1 = rd32(m, a4 + 0x0004u);           /* 0x0A6954 */

    if (a1 != 0u) {                                /* 0x0A6958 beq */
        uint32_t a0 = rd32(m, a5 - 0x0AE8u) - 4u;  /* 0x0A695C/0x0A6960 */
        wr32(m, a0, a1);                           /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, a5 - 0x0AE8u, a0);                 /* 0x0A6962 */
        wr8(m, a1 + 0x0013u, 0u);                  /* 0x0A6966 move.b #0,$13(a1) */
        wr32(m, a4 + 0x0004u, 0u);                 /* 0x0A696C move.l #0,$4(a4) */
    }
    r->a[7] += 4u;                                 /* 0x0A6974 rts */
}

/* 0x0039F0: unlink object A4 from the A5-0x60E2 double list, push the block on
 * the A5-0x60EE free list, drop its anim block and the A5-0x60F0 counter.
 * D1 is saved. */
static void s_39f0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d0, a0;

    d0 = rd32(m, a4 + 0x0034u);                    /* 0x0039F4 move.l $34(a4),d0 */
    if (d0 != 0u) {                                /* 0x0039F8 bne.b $3a0a */
        a0 = d0;                                   /* 0x003A0A movea.l d0,a0 */
        wr32(m, a0 + 0x0038u, rd32(m, a4 + 0x0038u)); /* 0x003A0C */
    } else {
        d0 = rd32(m, a4 + 0x0038u);                /* 0x0039FA */
        wr32(m, a5 - 0x60E6u, d0);                 /* 0x0039FE */
        if (d0 == 0u)                              /* 0x003A02 bne.b $3a12 */
            wr32(m, a5 - 0x60E2u, 0u);             /* 0x003A04 clr.l -$60e2(a5) */
    }
    d0 = rd32(m, a4 + 0x0038u);                    /* 0x003A12 */
    if (d0 != 0u) {                                /* 0x003A16 beq.b $3a22 */
        a0 = d0;                                   /* 0x003A18 movea.l d0,a0 */
        wr32(m, a0 + 0x0034u, rd32(m, a4 + 0x0034u)); /* 0x003A1A */
    } else {
        wr32(m, a5 - 0x60E2u, rd32(m, a4 + 0x0034u)); /* 0x003A22 */
    }
    a0 = rd32(m, a5 - 0x60EEu) - 4u;               /* 0x003A28 movea.l -$60ee(a5),a0 */
    wr32(m, a0, a4);                               /* 0x003A2C move.l a4,-(a0) */
    wr32(m, a5 - 0x60EEu, a0);                     /* 0x003A2E */
    if (rd32(m, a4 + 0x0004u) != 0u) {             /* 0x003A32 tst.l $4(a4) */
        push_long(m, r, 0x003A40u);                /* 0x003A3A jsr $a6954.l */
        s_a6954(m, r);
    }
    wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u)); /* 0x003A40 */
    r->a[7] += 4u;                                 /* 0x003A48 rts */
}

/* 0x14FA3C: drop every object hung on A4+0x38 that points back at A4. */
static void s_14fa3c(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0;

    if (rd32(m, a4 + 0x0040u) != 0u) {             /* 0x14FA3C tst.l $40(a4) */
        push_long(m, r, 0x14FA4Au);                /* 0x14FA44 jsr $15073c(pc) */
        s_15073c(m, r);
    }
    a0 = rd32(m, a4 + 0x0038u);                    /* 0x14FA4A movea.l $38(a4),a0 */
    for (;;) {
        if (a0 == 0u)                              /* 0x14FA4E tst.l a0 ; beq */
            break;
        if (rd32(m, a0 + 0x003Cu) != a4)           /* 0x14FA54 cmpa.l $3c(a0),a4 */
            break;
        if (rd32(m, a0) == 0u)                     /* 0x14FA5C tst.l (a0) */
            break;
        if ((rd16(m, a0 + 0x005Eu) & 0x0002u) == 0u) /* 0x14FA62 bftst {14:1} */
            break;
        {
            uint32_t sd0 = r->d[0], sa0 = a0, sa1 = r->a[1];

            push_long(m, r, a0);                   /* 0x14FA70 move.l a0,-(a7) */
            push_long(m, r, 0x14FA7Au);            /* 0x14FA72 jsr $14f41e(pc) */
            s_14f41e(m, r);
            r->a[7] += 4u;                         /* 0x14FA76 lea.l $4(a7),a7 */
            r->d[0] = sd0;                         /* 0x14FA7A movem.l (a7)+ */
            r->a[0] = sa0;
            r->a[1] = sa1;
        }
        a0 = rd32(m, a0 + 0x0038u);                /* 0x14FA7E movea.l $38(a0),a0 */
    }
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x14FA84 rts */
}

/* 0x14F41E: run the child object in the stack argument through 0x14FA3C,
 * 0x003B96 and the 0x0039F0 unlink, keeping A4. */
static void s_14f41e(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t e = r->a[7];                    /* return address is here */
    const uint32_t child = rd32(m, e + 4u);        /* 0x14F424 movea.l $8(a6),a4 */
    const uint32_t sa4 = r->a[4];

    r->a[4] = child;
    push_long(m, r, 0x14F42Eu);                    /* 0x14F428 jsr $14fa3c(pc) */
    s_14fa3c(m, r);
    push_long(m, r, 0x14F434u);                    /* 0x14F42E jsr $3b96.l */
    (void)Ea_003B96(m, r);
    push_long(m, r, 0x14F43Au);                    /* 0x14F434 jsr $39f0.l */
    s_39f0(m, r);
    r->a[4] = sa4;                                 /* 0x14F43A movea.l (a7)+,a4 */
    r->a[7] = e + 4u;                              /* 0x14F43E unlk a6 ; rts */
}

/* 0x14F348: on-screen gate on the object origin +0x46/+0x4A against the camera
 * origin A5+0x1BC4/0x1BC6. Inside both windows (cmp2 bounds [-0x10,0x150] and
 * [-0x10,0xEF]) it returns D0 = 0; outside it releases the A4+0x38 links, arms
 * the 0x3B96 handler at A4+0xC, the A4+0x34 script at +0x20 and phase 1 at
 * +0x44, and returns D0 = -1. */
static void s_14f348(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d0;

    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0046u) - rd16(m, a5 + 0x1BC4u))); /* 0x14F348 */
    if (!s_oob(m, 0x0014F38Au, (uint16_t)d0)) {    /* 0x14F350 cmp2.w ; bcs */
        d0 = set_word(d0, (uint16_t)(rd16(m, a4 + 0x004Au) - rd16(m, a5 + 0x1BC6u))); /* 0x14F358 */
        if (!s_oob(m, 0x0014F38Eu, (uint16_t)d0)) { /* 0x14F360 cmp2.w ; bcs */
            r->d[0] = set_word(d0, 0u);            /* 0x14F368 moveq #$0,d0 */
            r->a[7] += 4u;                         /* 0x14F36A rts */
            return;
        }
    }
    r->d[0] = d0;
    push_long(m, r, 0x14F370u);                    /* 0x14F36C bsr.w $14fa3c */
    s_14fa3c(m, r);
    wr32(m, a4 + 0x000Cu, 0x00003B96u);            /* 0x14F370 move.l #$3b96,$c(a4) */
    r->a[0] = a4 + 0x0034u;                        /* 0x14F378 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x14F37C move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 1u);                     /* 0x14F380 move.w #$1,$44(a4) */
    r->d[0] = 0xFFFFFFFFu;                         /* 0x14F386 moveq #$ff,d0 */
    r->a[7] += 4u;                                 /* 0x14F388 rts */
}

/* 0x15039A: is the map cell at A5+0x4A68 indexed by (D0.w - A5+0x1BC6)
 * one of the two special tiles 0xBBBB / 0x0B0B? Returns Z=1 (D0=0) when it
 * is, Z=0 (D0=-1) otherwise. Pops its own return address. */
static int s_15039a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    int z;

    if (rd16(m, a5 + 0x3790u) == 0u) {             /* 0x15039A tst.w ; bne 0x1503BE */
        uint32_t a0 = a5 + 0x4A68u;                /* 0x1503A2 lea */
        uint16_t v;

        r->a[0] = a0;
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC6u))); /* 0x1503A6 */
        v = rd16(m, a0 + 2u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x1503AA */
        if (v == 0xBBBBu || v == 0x0B0Bu) {        /* 0x1503B0 / 0x1503BA */
            r->d[0] = 0u;                          /* 0x1503C2 moveq #0,d0 */
            z = 1;
            goto out;
        }
    }
    r->d[0] = 0xFFFFFFFFu;                         /* 0x1503BE moveq #$ff,d0 */
    z = 0;
out:
    r->a[7] += 4u;                                 /* 0x1503C0/0x1503C4 rts */
    return z;
}

/* 0xBF906: score bonus from 0xBF8FA[(D0-9)*4], doubled when 0x15039A(A0+0xBE)
 * returns non-zero, added to A0+0x62, then queue sound *(0xC4E84). */
static void s_bf906(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t idx = (uint16_t)((uint16_t)r->d[0] - 9u); /* 0x0BF906 subi.w #$9,d0 */
    uint32_t d0 = rd32(m, 0x000BF8FAu + 4u * (uint32_t)(int32_t)(int16_t)idx); /* 0x0BF90A */
    int z;

    push_long(m, r, a0);                           /* 0x0BF90E movem.l d0/a0,-(a7) */
    push_long(m, r, d0);
    r->d[0] = set_word(d0, rd16(m, a0 + 0x00BEu)); /* 0x0BF912 move.w $be(a0),d0 */
    push_long(m, r, 0x000BF91Cu);                  /* 0x0BF916 jsr $15039a.l */
    z = s_15039a(m, r);
    d0 = rd32(m, r->a[7]);                         /* 0x0BF91C movem.l (a7)+,d0/a0 */
    a0 = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    if (!z)                                        /* 0x0BF920 beq.b $bf924 */
        d0 += d0;                                  /* 0x0BF922 add.l d0,d0 */
    wr32(m, a0 + 0x0062u, rd32(m, a0 + 0x0062u) + d0); /* 0x0BF924 add.l d0,$62(a0) */
    a0 = rd32(m, 0x000C4E84u);                     /* 0x0BF928 movea.l $c4e84.l,a0 */
    r->d[0] = d0;
    r->a[0] = a0;
    push_word(m, r, rd16(m, a0));                  /* 0x0BF92E move.w (a0),-(a7) */
    push_long(m, r, 0x000BF936u);                  /* 0x0BF930 jsr $2f3a.l */
    (void)Ea_002F3A(m, r);
    r->a[7] += 2u;                                 /* 0x0BF936 addq.l #$2,a7 */
    r->a[7] += 4u;                                 /* 0x0BF938 rts */
}

/* 0xBF93A: queue sound *(0xC4E84) through 0x2F3A, then bump A0+0xB4 by 0x64
 * while mode A0+0xB2 is 1 (clamped at 0x3E7). */
static void s_bf93a(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[0];
    const uint32_t p = rd32(m, 0x000C4E84u);       /* 0x0BF93C */

    push_long(m, r, a0);                           /* 0x0BF93A move.l a0,-(a7) */
    push_word(m, r, rd16(m, p));                   /* 0x0BF942 move.w (a0),-(a7) */
    push_long(m, r, 0x0BF94Au);                    /* 0x0BF944 jsr $2f3a.l */
    (void)Ea_002F3A(m, r);
    r->a[7] += 2u;                                 /* 0x0BF94A addq.l #$2,a7 */
    r->a[0] = rd32(m, r->a[7]);                    /* 0x0BF94C movea.l (a7)+,a0 */
    r->a[7] += 4u;
    if (rd16(m, a0 + 0x00B2u) != 1u) {             /* 0x0BF94E cmpi.w #$1,$b2(a0) */
        wr16(m, a0 + 0x00B2u, 1u);                 /* 0x0BF96C */
        wr16(m, a0 + 0x00B4u, 0x0064u);            /* 0x0BF972 */
    } else {
        wr16(m, a0 + 0x00B4u,
             (uint16_t)(rd16(m, a0 + 0x00B4u) + 0x0064u)); /* 0x0BF956 */
        if ((int16_t)rd16(m, a0 + 0x00B4u) > 0x03E7) /* 0x0BF95C ; ble */
            wr16(m, a0 + 0x00B4u, 0x03E7u);        /* 0x0BF964 */
    }
    r->a[7] += 4u;                                 /* 0x0BF96A/0x0BF978 rts */
}

/* 0xBF97A: queue the sound id at *(0xC4E84) through 0x2F3A, then bump the
 * fade counter A0+0xB4 by 0x14 while mode A0+0xB2 is 2 (clamped at 0x3E7). */
static void s_bf97a(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[0];
    const uint32_t p = rd32(m, 0x000C4E84u);       /* 0x0BF97C */

    push_long(m, r, a0);                           /* 0x0BF97A move.l a0,-(a7) */
    push_word(m, r, rd16(m, p));                   /* 0x0BF982 move.w (a0),-(a7) */
    push_long(m, r, 0x0BF98Au);                    /* 0x0BF984 jsr $2f3a.l */
    (void)Ea_002F3A(m, r);
    r->a[7] += 2u;                                 /* 0x0BF98A addq.l #$2,a7 */
    r->a[0] = rd32(m, r->a[7]);                    /* 0x0BF98C movea.l (a7)+,a0 */
    r->a[7] += 4u;
    if (rd16(m, a0 + 0x00B2u) != 2u) {             /* 0x0BF98E cmpi.w #$2,$b2(a0) */
        wr16(m, a0 + 0x00B2u, 2u);                 /* 0x0BF9AC */
        wr16(m, a0 + 0x00B4u, 0x0014u);            /* 0x0BF9B2 */
    } else {
        wr16(m, a0 + 0x00B4u,
             (uint16_t)(rd16(m, a0 + 0x00B4u) + 0x0014u)); /* 0x0BF996 */
        if ((int16_t)rd16(m, a0 + 0x00B4u) > 0x03E7) /* 0x0BF99C ; ble */
            wr16(m, a0 + 0x00B4u, 0x03E7u);        /* 0x0BF9A4 */
    }
    r->a[7] += 4u;                                 /* 0x0BF9AA/0x0BF9B8 rts */
}

/* 0xBF9BA / 0xBF9D4: add delta (5 or 10) to A0+0x106, clamp to 0x63 via
 * 0xBF9F0, and queue sound *(0xC4E84) through 0x2F3A. */
static void s_bf9ba_d4(const f3mem_t *m, f3regs_t *r, uint16_t delta,
                       uint32_t ret_f0, uint32_t ret_snd)
{
    uint32_t a0 = r->a[0];

    wr16(m, a0 + 0x0106u, (uint16_t)(rd16(m, a0 + 0x0106u) + delta)); /* 0x0BF9BA/0x0BF9D4 */
    push_long(m, r, ret_f0);                       /* 0x0BF9BE/0x0BF9DA bsr.w $bf9f0 */
    if ((int16_t)rd16(m, a0 + 0x0106u) > 0x0063)   /* 0x0BF9F0 cmpi.w #$63,$106(a0) ; ble */
        wr16(m, a0 + 0x0106u, 0x0063u);            /* 0x0BF9F8 */
    r->a[7] += 4u;                                 /* 0x0BF9FE rts */
    a0 = rd32(m, 0x000C4E84u);                     /* 0x0BF9C2/0x0BF9DE movea.l $c4e84.l,a0 */
    r->a[0] = a0;
    push_word(m, r, rd16(m, a0));                  /* 0x0BF9C8/0x0BF9E4 move.w (a0),-(a7) */
    push_long(m, r, ret_snd);                      /* 0x0BF9CA/0x0BF9E6 jsr $2f3a.l */
    (void)Ea_002F3A(m, r);
    r->a[7] += 2u;                                 /* 0x0BF9D0/0x0BF9EC addq.l #$2,a7 */
    r->a[7] += 4u;                                 /* 0x0BF9D2/0x0BF9EE rts */
}

/* 0xBF810: hand the record at the long stack argument to the per-index sound
 * handler from the 0xBF836 pointer table, provided the index word is below 12
 * and the record's first word is negative. D0/A0 are saved. */
static void s_bf810(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t e = r->a[7];                    /* return address is here */
    const uint16_t idx = rd16(m, e + 8u);          /* 0xBF810 cmpi.w #$c,$8(a7) */
    const uint32_t obj = rd32(m, e + 4u);          /* 0xBF81C movea.l $c(a7),a0 */
    const uint32_t sd0 = r->d[0], sa0 = r->a[0];

    if (idx < 0x000Cu) {                           /* 0xBF816 bcc $bf834 */
        push_long(m, r, sa0);                      /* 0xBF818 movem.l d0/a0,-(a7) */
        push_long(m, r, sd0);
        if ((int16_t)rd16(m, obj) < 0) {           /* 0xBF820 tst.w (a0) ; bpl $bf830 */
            /* 0xBF828 jsr ([$bf836,pc,d0.w*4]) */
            r->d[0] = set_word(sd0, idx);          /* 0xBF824 move.w $10(a7),d0 */
            r->a[0] = obj;
            push_long(m, r, 0x000BF82Eu);
            switch (idx) {
            case 0u:                               /* 0xBF836[0] = 0xBF93A */
                s_bf93a(m, r);
                break;
            case 1u:                               /* 0xBF836[1] = 0xBF97A */
                s_bf97a(m, r);
                break;
            case 2u:                               /* 0xBF836[2] = 0xBF9BA */
                s_bf9ba_d4(m, r, 5u, 0x000BF9C2u, 0x000BF9D0u);
                break;
            case 3u:                               /* 0xBF836[3] = 0xBF9D4 */
                s_bf9ba_d4(m, r, 10u, 0x000BF9DEu, 0x000BF9ECu);
                break;
            case 4u: case 5u: case 6u: case 7u: case 8u: /* 0xBF836[4..8] = 0xBF87A */
                (void)Ea_0BF87A(m, r);
                break;
            case 9u: case 10u: case 11u:           /* 0xBF836[9..11] = 0xBF906 */
                s_bf906(m, r);
                break;
            }
        }
        r->d[0] = rd32(m, r->a[7]);                /* 0xBF830 movem.l (a7)+,d0/a0 */
        r->a[0] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
    }
    r->a[7] = e + 4u;                              /* 0xBF834 rts */
}

/* 0x15ADC6: push the phase index and the record at A4+0xD4 and call 0xBF810
 * (the tail of 0x15AD9A). */
static void s_15adc6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    push_word(m, r, (uint16_t)r->d[0]);            /* 0x15ADC6 move.w d0,-(a7) */
    push_long(m, r, rd32(m, a4 + 0x00D4u));        /* 0x15ADC8 move.l $d4(a4),-(a7) */
    push_long(m, r, 0x15ADD2u);                    /* 0x15ADCC jsr $bf810.l */
    s_bf810(m, r);
    r->a[7] += 6u;                                 /* 0x15ADD2 addq.w #6,a7 */
    r->a[7] += 4u;                                 /* 0x15ADD4 rts */
}

/* 0x15AD9A: jump through the 12-entry word table at 0x15ADAE selected by
 * (A4+0x5A) - 0x141; every entry points at 0x15ADC6. */
static void s_15ad9a(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x005Au) - 0x0141u)); /* 0x15AD9A */
    uint16_t d1 = rd16(m, 0x0015ADAEu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u); /* 0x15ADA2 */
    uint32_t target = 0x0015ADAEu + (uint32_t)(int32_t)(int16_t)d1; /* 0x15ADAA jmp */

    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1);
    if (target == 0x0015ADC6u)
        s_15adc6(m, r);                            /* the only table target */
    else
        r->a[7] += 4u;                             /* no other handler: rts */
}

int Ea_15B03E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    if ((int16_t)rd16(m, a4 + 0x0056u) > 0) {      /* 0x15B03E tst.w $56(a4) ; bgt */
        push_long(m, r, 0x15B078u);                /* 0x15B072 jsr $14f348.l */
        s_14f348(m, r);
        (void)Ea_003AAC(m, r);                     /* 0x15B078 jmp $3aac.l */
        return 0;
    }

    push_long(m, r, 0x15B04Au);                    /* 0x15B044 jsr $14fa3c.l */
    s_14fa3c(m, r);
    push_long(m, r, 0x15B04Eu);                    /* 0x15B04A bsr.w $15ad9a */
    s_15ad9a(m, r);
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x005Au) - 0x0141u)); /* 0x15B04E */
    /* 0x15B056 move.l $15b07e(pc,d0.w),$1c(a4) */
    wr32(m, a4 + 0x001Cu,
         rd32(m, 0x0015B07Eu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u));
    r->a[0] = a4 + 0x0034u;                        /* 0x15B060 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x15B064 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x15B068 clr.w $44(a4) */
    (void)Ea_003AAC(m, r);                         /* 0x15B06C jmp $3aac.l */
    return 0;
}
