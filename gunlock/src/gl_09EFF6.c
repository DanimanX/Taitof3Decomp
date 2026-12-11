/* ROM 0x09EFF6: (re)start the "beam" object state: reset the timer fields,
 * seed the velocity at A4+0x64, and while the object is far ahead push its
 * two mirrored sprites through 0x02EA7C. Near/overshoot cases re-arm the
 * free-list at A4+0 and play sound 0x49. */
#include "gl_auto.h"

static int rom_0B562A(const f3mem_t *m, f3regs_t *r);

int Gl_09EFF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int32_t  q, rem;

    wr16(m, a4 + 0x48u, 0u);                      /* 0x09EFF6 clr.w $48(a4) */

    /* 0x09EFFA..0x09F006 fixed-point distance -> signed divide by 0x200 */
    r->d[0] = rd32(m, a4 + 0x0cu) - rd32(m, a5 - 0x2964u);
    q = (int32_t)r->d[0] / 0x200;                 /* divs.w #$200,d0 */
    rem = (int32_t)r->d[0] % 0x200;
    r->d[0] = ((uint32_t)rem << 16) | ((uint32_t)q & 0xFFFFu);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint16_t)((uint16_t)r->d[0] + rd16(m, a5 - 0x42f0u));  /* 0x09F006 */
    wr16(m, a4 + 0x4au, (uint16_t)r->d[0]);       /* 0x09F00A */

    r->d[0] = 0u;                                 /* 0x09F00E moveq #0,d0 */
    wr32(m, a4 + 0x60u, 0u);                      /* 0x09F010 */
    wr32(m, a4 + 0x64u, 0u);                      /* 0x09F014 */
    wr8(m, a4 + 0x68u, 0u);                       /* 0x09F018 sf.b $68(a4) */
    wr32(m, a4 + 0x04u, 0x0009F024u);             /* 0x09F01C move.l #$9f024,$4(a4) */

    if ((int16_t)rd16(m, a4 + 0x26u) <= 0x94) {   /* 0x09F024 cmpi.w #$94 ; bgt */
        if (rd8(m, a4 + 0x68u) == 0u) {           /* 0x09F02C tst.b ; bne */
            push_word(m, r, 0x0049u);             /* 0x09F032 move.w #$49,-(a7) */
            push_long(m, r, 0x09F03Cu);           /* 0x09F036 jsr $b562a.l */
            if (rom_0B562A(m, r) < 0)
                return -1;
            r->a[7] += 2u;                        /* 0x09F03C addq.l #2,a7 */
            wr8(m, a4 + 0x68u, 0xFFu);            /* 0x09F03E st.b $68(a4) */
        }
        r->d[1] = rd32(m, a4 + 0x64u) + 0x80u;    /* 0x09F042..0x09F046 */
        if ((int32_t)r->d[1] > 0x12000)           /* 0x09F04C ble */
            r->d[1] = 0x12000u;                   /* 0x09F054 */
        wr32(m, a4 + 0x64u, r->d[1]);             /* 0x09F05A */
        r->d[0] = rd32(m, a4 + 0x60u) + r->d[1];  /* 0x09F05E..0x09F062 */
        if (r->d[0] >= 0x780000u) {               /* 0x09F064 bcc $9f0ca */
            push_word(m, r, 0x0049u);             /* 0x09F0CA */
            push_long(m, r, 0x09F0D4u);           /* 0x09F0CE jsr $b57d2.l */
            Gl_0B57D2(m, r);
            r->a[7] += 2u;                        /* 0x09F0D4 addq.l #2,a7 */
            wr16(m, a4, 0u);                      /* 0x09F0D6 clr.w (a4) */
            r->a[7] += 4u;                        /* 0x09F0D8 rts */
            return 0;
        }
        wr32(m, a4 + 0x60u, r->d[0]);             /* 0x09F06C */
    }

    /* 0x09F070 */
    r->d[1] = (uint16_t)rd16(m, a4 + 0x4au) - (uint16_t)rd16(m, a5 - 0x42f0u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | ((uint32_t)(uint16_t)r->d[1]);
    if ((int16_t)r->d[1] >= 0x110) {              /* 0x09F078 cmpi.w #$110 ; bge */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x09F07E..0x09F09C */
    r->d[6] = (uint16_t)((uint16_t)rd16(m, a5 - 0x42f2u) - 0x90u);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | ((uint32_t)(uint16_t)(-(int16_t)r->d[6]));
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0098u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] - (uint16_t)rd16(m, a4 + 0x60u));
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0200u;
    r->a[0] = 0x000C4AC2u;

    push_word(m, r, (uint16_t)r->d[6]);           /* 0x09F09C movem.w d1/d6,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);
    push_long(m, r, 0x09F0A6u);                   /* 0x09F0A0 jsr $2ea7c.l */
    Gl_02EA7C(m, r);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);      /* 0x09F0A6 movem.w (a7)+ */
    r->d[6] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;

    /* 0x09F0AA..0x09F0BE second mirrored sprite */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0098u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] + (uint16_t)rd16(m, a4 + 0x60u));
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0201u;
    r->a[0] = 0x000C4AC8u;
    push_long(m, r, 0x09F0C4u);                   /* 0x09F0BE jsr $2ea7c.l */
    Gl_02EA7C(m, r);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);       /* 0x09F0C4 move.w d1,$26(a4) */

    r->a[7] += 4u;                                /* 0x09F0C8 rts */
    return 0;
}

/* 0x0B562A: sound gate; only the early-exit paths are modelled here. */
static int rom_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5d1cu) >= 0 &&
        (rd8(m, a5 - 0x5d50u) == 0u || rd8(m, a5 - 0x5cf7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7f5cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }
    return -1;  /* 0x0B5644.. sound queue path not decompiled */
}
