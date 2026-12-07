/* ROM 0x15FA18: turn the actor's map cell at A4+0x46/0x4A into a sound
 * command.  0xBDE8C maps the position to a 4-bit cell kind, the 0x15FA48 word
 * table converts that to 0 or 0xE0, the sum with 0x26 is pushed and handed to
 * the byte-code runner 0x003136, which executes the command record's first
 * opcode.  D0/D1/A0 are saved and restored. */
#include "ea_auto.h"

/* bfextu (a0){d0:4},d0 at 0x0BDEAE: the bit offset is D0 = column * 4, so it reads nibble `col` of the row. */
#define EA_MAP_NIB(m, a0, col) ((uint32_t)((rd8((m), (a0) + ((uint32_t)(col) >> 1)) >> (((col) & 1u) ? 0u : 4u)) & 0x0Fu))

/* ROM 0x003178: play the sound named by the record's first byte (masked to 7
 * bits) when A5-0x7EAC still holds it, clearing the slot and pushing two
 * 0x2E8C blocks. */
static void h_003178(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, d2, a2;

    d0 = rd8(m, a0);                                    /* 0x003178 moveq #0,d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 & 0x7Fu);    /* 0x00317C andi.b #$7F */
    a2 = a5 - 0x7EACu;                                  /* 0x003180 */
    d2 = (r->d[2] & 0xFFFFFF00u) |                      /* 0x003184 move.b (a2,d0.w),d2 */
         rd8(m, a2 + (uint32_t)(uint16_t)d0);
    if ((uint8_t)d2 == 0u)                              /* 0x003188 beq 0x31AE */
        return;
    wr8(m, a2 + (uint32_t)(uint16_t)d0, 0u);            /* 0x00318A clr.b */
    a2 = a5 - 0x7E2Cu;                                  /* 0x00318E */
    wr16(m, a2, 0x0486u);                               /* 0x003192 */
    a2 += 2u;
    wr8(m, a2, (uint8_t)d2);                            /* 0x003196 */
    a2 += 1u;
    wr8(m, a2, 0u);                                     /* 0x003198 */
    push_long(m, r, 0x00319Cu);                         /* 0x00319C bsr 0x2E8C */
    Ea_002E8C(m, r);
    a2 = a5 - 0x7E2Cu;                                  /* 0x0031A0 */
    wr16(m, a2, 0x0382u);                               /* 0x0031A4 */
    a2 += 2u;
    wr8(m, a2, (uint8_t)d2);                            /* 0x0031A8 */
    push_long(m, r, 0x0031AAu);                         /* 0x0031AA bsr 0x2E8C */
    Ea_002E8C(m, r);
    r->d[0] = d0;
    r->d[2] = d2;
}

/* ROM 0x0031B0: play the entry named by the record's first two bytes
 * (index-1)<<3 | byte 2, once, when A5-0x6152 and A5-0x6171 both flag it. */
static void h_0031B0(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, a2, a3;

    d0 = rd8(m, a0);                                    /* 0x0031B0 moveq #0,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);   /* 0x0031B4 subi.w #1 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 3);   /* 0x0031B8 asl.w #3 */
    d0 = (d0 & 0xFFFFFF00u) |                           /* 0x0031BA add.b 2(a0),d0 */
         (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u));
    /* $9eae(a5) and $9e8f(a5) are SIGNED 16-bit: A5-0x6152 and A5-0x6171 */
    a3 = a5 - 0x6152u + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2); /* 0x0031BE */
    if (rd16(m, a3) == 0u)                              /* 0x0031C4 tst.w / beq */
        return;
    a2 = a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;  /* 0x0031C8 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a2);               /* 0x0031CE move.b (a2),d0 */
    if ((uint8_t)d0 == 0u)                              /* 0x0031D0 beq 0x31EA */
        return;
    wr16(m, a3, 0u);                                    /* 0x0031D2 clr.w (a3) */
    wr8(m, a2, 0u);                                     /* 0x0031D4 clr.b (a2) */
    a2 = a5 - 0x7E2Cu;                                  /* 0x0031D6 */
    wr16(m, a2, 0x058Fu);                               /* 0x0031DA */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                             /* 0x0031DE move.b (a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));                        /* 0x0031E0 */
    a2 += 1u;
    wr8(m, a2, (uint8_t)d0);                            /* 0x0031E4 move.b d0,(a2)+ */
    push_long(m, r, 0x0031E6u);                         /* 0x0031E6 bsr 0x2E8C */
    Ea_002E8C(m, r);
    r->d[0] = d0;
}

/* ROM 0x003136: run the sound command record A5-0x7EB4[arg] through the
 * 0x316E offset table; the handler may advance D1, which is doubled back into
 * the 0xC00000 port at +0x480. */
static void h_003136(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t sv_d[3], sv_a[4], i;
    uint32_t d0, d1, a0, a1, target;

    for (i = 0; i < 3; i++)                             /* 0x003136 movem.l d0-d2/a0-a3 */
        sv_d[i] = r->d[i];
    for (i = 0; i < 4; i++)
        sv_a[i] = r->a[i];

    d0 = rd16(m, sp + 4u);                              /* 0x00313A move.w 0x20(a7),d0 */
    a1 = 0x00C00000u;                                   /* 0x00313E lea 0xC00000,a1 */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);         /* 0x003144 move.w / lsr.w #1 */
    a0 = rd32(m, a5 - 0x7EB4u);                         /* 0x00314A movea.l -$7eb4(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x00314E */
    d0 = rd8(m, a0);                                    /* 0x003152 moveq #0,d0 ; 0x003154 */
    a0 += 1u;
    d0 = (uint32_t)rd16(m, 0x0000316Eu + (uint32_t)((uint16_t)d0 * 2)); /* 0x003156 */
    target = 0x0000316Eu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;    /* 0x00315E */
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;             /* live D1 for the handler */
    if (target == 0x00003178u)
        h_003178(m, r, a0);
    else if (target == 0x000031B0u)
        h_0031B0(m, r, a0);
    /* 0x0031EC is a bare rts: the other entries do nothing */
    d1 = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);   /* 0x003162 add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1);                           /* 0x003164 move.w d1,0x480(a1) */
    for (i = 0; i < 3; i++)
        r->d[i] = sv_d[i];
    for (i = 0; i < 4; i++)
        r->a[i] = sv_a[i];
    r->a[7] = sp + 4u;                                  /* 0x00316C rts */
}

/* ROM 0x0BDE8C: A5+0x9A0 is the base of a row-pointer table; (D0,D1) become
 * the cell coordinates (x - A5+0x9A4, y - A5+0x9A6) >> 3, rejected when out of
 * the A5+0x9A8 / A5+0x9AA ranges (D0 = 0); otherwise D0 = the top nibble of
 * the cell byte found through the row pointer. */
static void h_0BDE8C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d0, d1;
    uint32_t a0;

    d1 = (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x9A6u)); /* 0x0BDE8C sub.w */
    d1 = (uint16_t)((int16_t)d1 >> 3);                  /* 0x0BDE90 asr.w #3 */
    r->d[1] = set_word(r->d[1], d1);
    if (d1 >= rd16(m, a5 + 0x9AAu))                     /* 0x0BDE92 cmp.w / bcc */
        goto zero;

    d0 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x9A4u)); /* 0x0BDE98 sub.w */
    d0 = (uint16_t)((int16_t)d0 >> 3);                  /* 0x0BDE9C asr.w #3 */
    r->d[0] = set_word(r->d[0], d0);
    if (d0 >= rd16(m, a5 + 0x9A8u))                     /* 0x0BDE9E cmp.w / bcc */
        goto zero;

    a0 = rd32(m, rd32(m, a5 + 0x9A0u) +                 /* 0x0BDEA4 ext.l ; lsl.l #2 */
              (uint32_t)((int32_t)(int16_t)d1 * 4));    /* 0x0BDEA8 ([$9a0,a5],d1.w*4) */
    r->a[0] = a0;
    r->d[0] = EA_MAP_NIB(m, a0, (uint32_t)d0);           /* 0x0BDEAE bfextu (a0){0:4} */
    r->a[7] += 4u;                                      /* 0x0BDEB2 rts */
    return;

zero:                                                   /* 0x0BDEB4 moveq #0,d0 */
    r->d[0] = 0x00000000u;
    r->a[7] += 4u;                                      /* 0x0BDEB6 rts */
}

static int ea_15fa18_body(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a7p, d0w;
    uint16_t v;

    push_movem(m, r, 0x0103u);                     /* 0x15FA18 movem.l d0-d1/a0,-(a7) */
    a7p = r->a[7];

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au)); /* 0x15FA1C move.w $4a(a4),d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u)); /* 0x15FA20 move.w $46(a4),d0 */
    push_long(m, r, 0x0015FA2Au);                  /* 0x15FA24 jsr $bde8c */
    h_0BDE8C(m, r);

    r->d[1] = set_word(r->d[1], 0x0026u);          /* 0x15FA2A move.w #$26,d1 */
    r->a[0] = 0x0015FA48u;                         /* 0x15FA2E lea $15fa48(pc),a0 */
    /* 0x15FA32 nop */
    d0w = (uint16_t)r->d[0];
    v = rd16(m, 0x0015FA48u + (uint32_t)((uint16_t)d0w * 2)); /* 0x15FA34 move.w (a0,d0.w*2) */
    r->d[0] = set_word(r->d[0], v);
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + v)); /* 0x15FA38 add.w */
    push_word(m, r, (uint16_t)r->d[1]);            /* 0x15FA3A move.w d1,-(a7) */
    push_long(m, r, 0x0015FA42u);                  /* 0x15FA3C jsr $3136 */
    h_003136(m, r);
    r->a[7] += 2u;                                 /* 0x15FA42 lea 2(a7),a7 */
    /* 0x15FA46 bra $15fa58: epilogue */

    r->d[0] = rd32(m, a7p + 0x00u);                /* 0x15FA58 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, a7p + 0x04u);
    r->a[0] = rd32(m, a7p + 0x08u);
    r->a[7] += 4u;                                 /* 0x15FA5C rts */
    return 0;
}

/* 0x15FA18 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_15FA18(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_15fa18_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
