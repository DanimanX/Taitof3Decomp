/* ROM 0x02ACE4: recursive binary-search-like routine that processes 8-bit
 * chunks of a value, accumulating a bitmask in D0 and a running sum in D1 */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02ACE4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02AD7Au: goto L_02AD7A;          /* entered by a branch from another fragment */
    default: break;
    }
    push_long(m, r, r->d[7]);                                        /* 0x02ACE4 movem.l d2-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    r->d[5] = rd32(m, r->a[3] + 8u);                                 /* 0x02ACE8 move.l $8(a3), d5 */
    r->d[6] = rd32(m, r->a[3] + 0x3Cu);                              /* 0x02ACEC move.l $3c(a3), d6 */
    r->d[7] = rd32(m, r->a[3] + 0x40u);                              /* 0x02ACF0 move.l $40(a3), d7 */
    r->d[6] -= r->d[7];                                              /* 0x02ACF4 sub.l d7, d6 */
    r->d[0] = 0u;                                                    /* 0x02ACF6 moveq #$0, d0 */
    r->d[1] = 0u;                                                    /* 0x02ACF8 moveq #$0, d1 */
    r->d[1] = set_word(r->d[1], 0x100u);                             /* 0x02ACFA move.w #$100, d1 */
    r->d[4] = 8u;                                                    /* 0x02ACFE moveq #$8, d4 */
    r->d[5] = (uint32_t)((int32_t)r->d[5] >> ((r->d[4] & 63u) > 31u ? 31 : (r->d[4] & 63u))); /* 0x02AD00 asr.l d4, d5 */
    r->d[6] = (uint32_t)((int32_t)r->d[6] >> ((r->d[4] & 63u) > 31u ? 31 : (r->d[4] & 63u))); /* 0x02AD02 asr.l d4, d6 */
    r->d[7] = (uint32_t)((int32_t)r->d[7] >> ((r->d[4] & 63u) > 31u ? 31 : (r->d[4] & 63u))); /* 0x02AD04 asr.l d4, d7 */
    r->d[2] = r->d[6];                                               /* 0x02AD06 move.l d6, d2 */
    r->d[2] = (r->d[4] & 63u) > 31u ? 0u : r->d[2] << (r->d[4] & 63u); /* 0x02AD08 asl.l d4, d2 */
    r->d[3] = r->d[7];                                               /* 0x02AD0A move.l d7, d3 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);                     /* 0x02AD0C swap d3 */
    r->d[3] = set_word(r->d[3], 0u);                                 /* 0x02AD0E clr.w d3 */
    r->d[5] += r->d[2];                                              /* 0x02AD10 add.l d2, d5 */
    r->d[5] += r->d[3];                                              /* 0x02AD12 add.l d3, d5 */
    r->d[3] = r->d[7];                                               /* 0x02AD14 move.l d7, d3 */
    r->d[3] = (r->d[4] & 63u) > 31u ? 0u : r->d[3] << (r->d[4] & 63u); /* 0x02AD16 asl.l d4, d3 */
    r->d[6] += r->d[3];                                              /* 0x02AD18 add.l d3, d6 */
    if ((int32_t)r->d[5] <= 0) goto L_02AD36;                        /* 0x02AD1A tst.l d5 ; 0x02AD1C ble.b $2ad36 */
L_02AD1E:
    r->d[2] = rd32(m, r->a[7]);                                      /* 0x02AD1E movem.l (a7)+, d2-d7 */
    r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                                        /* 0x02AD22 tst.w d0 ; 0x02AD24 rts */
    r->a[7] += 4u;
    return 0;
L_02AD36:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                  /* 0x02AD36 move.w d1, d0 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));           /* 0x02AD38 subq.w #$1, d4 */
    if ((int16_t)r->d[4] < 0) goto L_02AD1E;                         /* 0x02AD3A bmi.b $2ad1e */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - rd16(m, 0x02AD26u + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u))); /* 0x02AD3C sub.w $2ad26(pc, d4.w), d1; DATA 0x02AD26-0x02AD35: the 8 words 1,2,4..128 indexed by D4 */
    r->d[2] = r->d[6];                                               /* 0x02AD40 move.l d6, d2 */
    r->d[2] = (r->d[4] & 63u) > 31u ? 0u : r->d[2] << (r->d[4] & 63u); /* 0x02AD42 asl.l d4, d2 */
    r->d[3] = r->d[7];                                               /* 0x02AD44 move.l d7, d3 */
    r->d[3] = (r->d[4] & 63u) > 31u ? 0u : r->d[3] << (r->d[4] & 63u); /* 0x02AD46 asl.l d4, d3 */
    r->d[3] = (r->d[4] & 63u) > 31u ? 0u : r->d[3] << (r->d[4] & 63u); /* 0x02AD48 asl.l d4, d3 */
    r->d[5] -= r->d[2];                                              /* 0x02AD4A sub.l d2, d5 */
    r->d[5] -= r->d[3];                                              /* 0x02AD4C sub.l d3, d5 */
    r->d[3] = r->d[7];                                               /* 0x02AD4E move.l d7, d3 */
    r->d[3] = (r->d[4] & 63u) > 31u ? 0u : r->d[3] << (r->d[4] & 63u); /* 0x02AD50 asl.l d4, d3 */
    r->d[6] -= r->d[3];                                              /* 0x02AD52 sub.l d3, d6 */
    if ((int32_t)r->d[5] <= 0) goto L_02AD36;                        /* 0x02AD54 tst.l d5 ; 0x02AD56 ble.b $2ad36 */
L_02AD58:
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));           /* 0x02AD58 subq.w #$1, d4 */
    if ((int16_t)r->d[4] < 0) goto L_02AD1E;                         /* 0x02AD5A bmi.b $2ad1e */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + rd16(m, 0x02AD26u + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u))); /* 0x02AD5C add.w $2ad26(pc, d4.w), d1 */
    r->d[2] = r->d[6];                                               /* 0x02AD60 move.l d6, d2 */
    r->d[2] = (r->d[4] & 63u) > 31u ? 0u : r->d[2] << (r->d[4] & 63u); /* 0x02AD62 asl.l d4, d2 */
    r->d[3] = r->d[7];                                               /* 0x02AD64 move.l d7, d3 */
    r->d[3] = (r->d[4] & 63u) > 31u ? 0u : r->d[3] << (r->d[4] & 63u); /* 0x02AD66 asl.l d4, d3 */
    r->d[3] = (r->d[4] & 63u) > 31u ? 0u : r->d[3] << (r->d[4] & 63u); /* 0x02AD68 asl.l d4, d3 */
    r->d[5] += r->d[2];                                              /* 0x02AD6A add.l d2, d5 */
    r->d[5] += r->d[3];                                              /* 0x02AD6C add.l d3, d5 */
    r->d[3] = r->d[7];                                               /* 0x02AD6E move.l d7, d3 */
    r->d[3] = (r->d[4] & 63u) > 31u ? 0u : r->d[3] << (r->d[4] & 63u); /* 0x02AD70 asl.l d4, d3 */
    r->d[6] += r->d[3];                                              /* 0x02AD72 add.l d3, d6 */
    if ((int32_t)r->d[5] <= 0) goto L_02AD36;                        /* 0x02AD74 tst.l d5 ; 0x02AD76 ble.b $2ad36 */
    if ((int32_t)r->d[5] > 0) goto L_02AD58;                         /* 0x02AD78 bgt.b $2ad58 */
L_02AD7A:
    CALL(Kk_02ACE4, 0x02ACE4u, 0x02AD7Eu);                           /* 0x02AD7A jsr $2ace4(pc) */
    if ((uint16_t)r->d[0] == 0u) goto L_02AD9A;                      /* 0x02AD7E beq.b $2ad9a */
    r->d[1] *= rd32(m, r->a[3] + 0x34u);                             /* 0x02AD80 muls.l $34(a3), d1 */
    r->d[1] += rd32(m, r->a[3] + 4u);                                /* 0x02AD86 add.l $4(a3), d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                     /* 0x02AD8A swap d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - rd16(m, r->a[2] + 4u))); /* 0x02AD8C sub.w $4(a2), d1 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02AD9A;          /* 0x02AD90 btst.b #$0, $c(a2) ; 0x02AD96 beq.b $2ad9a */
    r->d[1] = set_word(r->d[1], (uint16_t)-(int32_t)r->d[1]);        /* 0x02AD98 neg.w d1 */
L_02AD9A:
    r->pc = rd32(m, r->a[7]);                                        /* 0x02AD9A tst.l d0 ; 0x02AD9C rts */
    r->a[7] += 4u;
    return 0;
}
