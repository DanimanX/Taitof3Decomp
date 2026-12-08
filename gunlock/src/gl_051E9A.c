/* ROM 0x051E9A: draw this boss part's muzzle-flash sprites (or, when the
 * "spawn" byte at A4+0x64 is set, queue two explosion children).
 *
 *   051E9A  if byte(A4+0x64) != 0 -> 0x051F20 (spawn path)
 *   051EA2  spawn3(0x10-W(A4+0x294), 0xAC, 0x9C, tbl 0xC49B2)   jsr 0x2A254
 *   051EBC  spawn3(0xF0+W(A4+0x294), 0xAC, 0x9C, tbl 0xC49B8)   jsr 0x2A254
 *   051ED6  if !(byte(A4+0x299) & 1)
 *   051EDE      spawn4(0x26+W, 0xAC, 0xA6, 0x56, tbl 0xC1BFA)   jsr 0x2A794
 *   051EFA  if !(byte(A4+0x299) & 2)
 *   051F04      spawn4(0xDA-W, 0xAC, 0xA6, 0x56, tbl 0xC1BFA)   jmp 0x2A794
 *   051FBC  rts
 *   051F20  state = 0x51FBC ; alloc two 0x40-byte records (id 0x1B, handler
 *           from the 0x3904C table) at A5-related positions and hand them this
 *           object as parent.
 *
 * Note: the W() value read at A4+0x294 is the part's "fade" word. Every
 * captured call has byte(A4+0x64)==0 and (byte(A4+0x299) & 3)==0, so the
 * first two spawn3 calls and the final tail call are what the capture checks;
 * the 0x051F20 block and the two btst skips are written but not reached. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate one 0x180-stride object record.
 *   in: D0,D1,D2 (stored at +8/+0xC/+0x10), D3 = word id (stored at +0), D4 (at +0x40)
 *   out: A1 = record (0 if none free), Z = (A1 == 0); D7 preserved.
 * Scans 48 slots of 0x180 bytes from 0x414208 upwards (0x418A08 downwards when
 * the byte at A5+0x6209 has bit 7 clear after the not.b toggle). */
static void sAlloc_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7w = 0x002Fu;
    uint16_t d3w = (uint16_t)r->d[3];
    uint8_t b;

    push_long(m, r, r->d[7]);                          /* 0x03A3B8 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6209u);                /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                           /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;                              /* 0x03A3DE */
        for (;;) {
            a1 -= 0x180u;                              /* 0x03A3E8 lea -$180(a1),a1 */
            if (rd16(m, a1) == 0u)                     /* 0x03A3EC tst.w (a1) ; beq */
                break;
            if (--d7w == 0xFFFFu) {                    /* 0x03A3F0 dbra d7,$3a3e8 */
                goto exhausted;
            }
        }
    } else {
        a1 = 0x00414208u;                              /* 0x03A3C0 */
        for (;;) {
            if (rd16(m, a1) == 0u)                     /* 0x03A3CA tst.w (a1) ; beq */
                break;
            a1 += 0x180u;                              /* 0x03A3CE lea $180(a1),a1 */
            if (--d7w == 0xFFFFu) {                    /* 0x03A3D2 dbra d7,$3a3ca */
                goto exhausted;
            }
        }
    }

    wr16(m, a1, d3w);                                  /* 0x03A3FC move.w d3,(a1) */
    wr32(m, a1 + 4u, rd32(m, 0x0003904Cu +
                           (uint32_t)(int32_t)(int16_t)d3w * 4u)); /* 0x03A3FE */
    wr32(m, a1 + 8u, r->d[0]);                         /* 0x03A406 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 12u, r->d[1]);
    wr32(m, a1 + 16u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                      /* 0x03A40C move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                           /* 0x03A410 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                           /* 0x03A414 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                           /* 0x03A418 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                      /* 0x03A41C move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                      /* 0x03A422 move.w #$7ff,$26(a1) */
    r->a[1] = a1;
    r->d[7] = rd32(m, r->a[7]);                        /* 0x03A428 move.l (a7)+,d7 */
    r->a[7] += 4u;
    return;                                            /* 0x03A42A tst.l a1 ; 0x03A42C rts */

exhausted:
    r->a[1] = 0u;                                      /* 0x03A3D6 / 0x03A3F4 suba.l a1,a1 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

int Gl_051E9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w = rd16(m, a4 + 0x294u);

    if (rd8(m, a4 + 0x64u) != 0u) {                    /* 0x051E9E bne.w $51f20 */
        wr32(m, a4 + 0x290u, 0x00051FBCu);             /* 0x051F20 move.l #$51fbc,$290(a4) */

        r->d[0] = 0xFFFFB800u;                         /* 0x051F28 move.l #$ffffb800,d0 */
        r->d[1] = 0x00010200u;                         /* 0x051F2E move.l #$10200,d1 */
        r->d[2] = 0xFFFFFF00u;                         /* 0x051F34 move.l #$ffffff00,d2 */
        r->d[3] = 0x0000001Bu;                         /* 0x051F3A moveq #$1b,d3 */
        r->d[4] = 0x40010002u;                         /* 0x051F3C move.l #$40010002,d4 */
        push_long(m, r, 0x051F48u);                    /* 0x051F42 jsr $3a3b8 */
        sAlloc_03A3B8(m, r);
        if (r->a[1] != 0u) {                           /* 0x051F48 beq.b $51fbc */
            uint32_t a1 = r->a[1];
            r->a[0] = a4 + 8u;                         /* 0x051F4A lea $8(a4),a0 */
            wr32(m, a1 + 0x3Cu, r->a[0]);              /* 0x051F4E move.l a0,$3c(a1) */
            wr32(m, a1 + 0x60u, 0x00052478u);          /* 0x051F52 move.l #$52478,$60(a1) */
            wr32(m, a1 + 0x18u, rd32(m, a4 + 0x18u));  /* 0x051F5A movem.l $18(a4),d0-d2 */
            wr32(m, a1 + 0x1Cu, rd32(m, a4 + 0x1Cu));  /* 0x051F60 movem.l d0-d2,$18(a1) */
            wr32(m, a1 + 0x20u, rd32(m, a4 + 0x20u));
            wr8(m, a1 + 0x64u, (uint8_t)(rd8(m, a5 - 0x7F09u) & 1u)); /* 0x051F66..0x051F6E */

            r->d[0] = 0x00004800u;                     /* 0x051F72 move.l #$4800,d0 */
            r->d[1] = 0x00010200u;                     /* 0x051F78 */
            r->d[2] = 0xFFFFFF00u;                     /* 0x051F7E */
            r->d[3] = 0x0000001Bu;                     /* 0x051F84 */
            r->d[4] = 0x40010002u;                     /* 0x051F86 */
            push_long(m, r, 0x051F92u);                /* 0x051F8C jsr $3a3b8 */
            sAlloc_03A3B8(m, r);
            if (r->a[1] != 0u) {                       /* 0x051F92 beq.b $51fbc */
                a1 = r->a[1];
                r->a[0] = a4 + 8u;                     /* 0x051F94 */
                wr32(m, a1 + 0x3Cu, r->a[0]);          /* 0x051F98 */
                wr32(m, a1 + 0x60u, 0x00052478u);      /* 0x051F9C */
                wr32(m, a1 + 0x18u, rd32(m, a4 + 0x18u)); /* 0x051FA4 */
                wr32(m, a1 + 0x1Cu, rd32(m, a4 + 0x1Cu)); /* 0x051FAA */
                wr32(m, a1 + 0x20u, rd32(m, a4 + 0x20u));
                wr8(m, a1 + 0x64u, (uint8_t)(rd8(m, a5 - 0x7F09u) & 1u)); /* 0x051FB0..0x051FB8 */
            }
        }
        r->a[7] += 4u;                                 /* 0x051FBC rts */
        return 0;
    }

    r->d[0] = (uint16_t)(0x0010u - w);                 /* 0x051EA2..0x051EA4 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00ACu;       /* 0x051EA8 move.w #$ac,d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x009Cu;       /* 0x051EAC move.w #$9c,d3 */
    r->a[0] = 0x000C49B2u;                             /* 0x051EB0 lea $c49b2.l,a0 */
    push_long(m, r, 0x051EBCu);                        /* 0x051EB6 jsr $2a254 */
    Gl_02A254(m, r);

    r->d[0] = (0xFFFFFFF0u & 0xFFFF0000u) | (uint16_t)(0xFFF0u + w); /* 0x051EBC moveq #$f0,d0 (sign-extended) ; add.w */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00ACu;       /* 0x051EC2 move.w #$ac,d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x009Cu;       /* 0x051EC6 move.w #$9c,d3 */
    r->a[0] = 0x000C49B8u;                             /* 0x051ECA lea $c49b8.l,a0 */
    push_long(m, r, 0x051ED6u);                        /* 0x051ED0 jsr $2a254 */
    Gl_02A254(m, r);

    if ((rd8(m, a4 + 0x299u) & 0x01u) == 0u) {         /* 0x051ED6 btst.b #0 ; 0x051EDC bne */
        r->d[0] = (uint16_t)(0x0026u + w);             /* 0x051EDE moveq #$26,d0 ; add.w */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00ACu;   /* 0x051EE4 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x00A6u;   /* 0x051EE8 */
        r->d[4] = 0x00000056u;                         /* 0x051EEC moveq #$56,d4 */
        r->a[0] = 0x000C1BFAu;                         /* 0x051EEE lea $c1bfa.l,a0 */
        push_long(m, r, 0x051EFAu);                    /* 0x051EF4 jsr $2a794 */
        Gl_02A794(m, r);
    }

    if ((rd8(m, a4 + 0x299u) & 0x02u) != 0u) {         /* 0x051EFA btst.b #1 ; 0x051F00 bne.w $51fbc */
        r->a[7] += 4u;                                 /* 0x051FBC rts */
        return 0;
    }

    /* 0x051F04..0x051F1A: tail call, the callee's rts returns to our caller. */
    r->d[0] = (0xFFFFFFDAu & 0xFFFF0000u) | (uint16_t)(0xFFDAu - w); /* moveq #$da sign-extends */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00ACu;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x00A6u;
    r->d[4] = 0x00000056u;
    r->a[0] = 0x000C1BFAu;
    Gl_02A794(m, r);                                   /* 0x051F1A jmp $2a794.l */
    return 0;
}
