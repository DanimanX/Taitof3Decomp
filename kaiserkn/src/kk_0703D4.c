/* ROM 0x0703D4: angle (0..FF, D0.b) of the vector (D0,D1) -> (D2,D3) from the byte table 0x070AC0 (64 x 64 entries of 2 bytes):
 * one block per quadrant; the larger difference selects the scale (1, 1/2 .. 1/32). 0x1000 or more: D0 = D1 = -1. */
#include "kk_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t byte)
{
    return (reg & 0xFFFFFF00u) | byte;
}

int Kk_0703D4(const f3mem_t *m, f3regs_t *r)
{
    goto L_0703D4;
L_0703CE:
    r->d[0] = 0xFFFFFFFFu;                                          /* 0x0703CE moveq #$ff, d0 */
    r->d[1] = 0xFFFFFFFFu;                                          /* 0x0703D0 moveq #$ff, d1 */
    r->a[7] += 4u; return 0;                                        /* 0x0703D2 rts */
L_0703D4:
    r->a[0] = 0x00070AC0u;                                          /* 0x0703D4 lea.l $70ac0(pc), a0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - (uint16_t)r->d[1])); /* 0x0703D8 sub.w d1, d3 */
    if ((int16_t)(uint16_t)r->d[3] < 0) goto L_070692;              /* 0x0703DA bmi.w $70692 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[0])); /* 0x0703DE sub.w d0, d2 */
    if ((int16_t)(uint16_t)r->d[2] < 0) goto L_070532;              /* 0x0703E0 bmi.w $70532 */
    if ((uint16_t)r->d[3] >= (uint16_t)r->d[2]) goto L_0703EC;      /* 0x0703E4..0x0703E6 cmp.w d2, d3 ; bcc.b $703ec */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); goto L_0703EE;  /* 0x0703E8 move.w d2, d0 ; 0x0703EA bra.b $703ee */
L_0703EC:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                 /* 0x0703EC move.w d3, d0 */
L_0703EE:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0020u)); /* 0x0703EE addi.w #$20, d0 */
    if ((uint16_t)r->d[0] >= 0x1000u) goto L_0703CE;                /* 0x0703F2..0x0703F6 cmpi.w #$1000, d0 ; bcc.b $703ce */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 6)); /* 0x0703F8 lsr.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0703FA add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00070404u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x0703FC move.w $70404(pc, d0.w), d0 */
    switch (0x070404u + (uint32_t)(int32_t)(int16_t)r->d[0]) {      /* 0x070400 jmp $70404(pc, d0.w) */
    case 0x070484u: goto L_070484;
    case 0x070492u: goto L_070492;
    case 0x0704AAu: goto L_0704AA;
    case 0x0704C4u: goto L_0704C4;
    case 0x0704DEu: goto L_0704DE;
    case 0x0704F8u: goto L_0704F8;
    case 0x070516u: goto L_070516;
    default: return -1;
    }
    /* DATA 0x070404-0x070483: 64 word offsets of the jmp at 0x070400 (index = (max + 0x20) >> 6, below 0x1000 >> 6) */
L_070484:
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 6)); /* 0x070484 lsl.w #$6, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x070486 add.w d3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2])); /* 0x070488 add.w d2, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x07048A move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(0u - (uint8_t)r->d[0]));  /* 0x07048E neg.b d0 */
    r->a[7] += 4u; return 0;                                        /* 0x070490 rts */
L_070492:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0001u)); /* 0x070492 addq.w #$1, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x070494 addq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 6)); /* 0x070496 lsl.w #$6, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x070498 andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x07049C andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x0704A0 add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x0704A2 move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(0u - (uint8_t)r->d[0]));  /* 0x0704A6 neg.b d0 */
    r->a[7] += 4u; return 0;                                        /* 0x0704A8 rts */
L_0704AA:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0002u)); /* 0x0704AA addq.w #$2, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0002u)); /* 0x0704AC addq.w #$2, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 5)); /* 0x0704AE lsl.w #$5, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x0704B0 andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 1)); /* 0x0704B4 lsr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x0704B6 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x0704BA add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x0704BC move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(0u - (uint8_t)r->d[0]));  /* 0x0704C0 neg.b d0 */
    r->a[7] += 4u; return 0;                                        /* 0x0704C2 rts */
L_0704C4:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0004u)); /* 0x0704C4 addq.w #$4, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0004u)); /* 0x0704C6 addq.w #$4, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 4)); /* 0x0704C8 lsl.w #$4, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x0704CA andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 2)); /* 0x0704CE lsr.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x0704D0 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x0704D4 add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x0704D6 move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(0u - (uint8_t)r->d[0]));  /* 0x0704DA neg.b d0 */
    r->a[7] += 4u; return 0;                                        /* 0x0704DC rts */
L_0704DE:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0008u)); /* 0x0704DE addq.w #$8, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0008u)); /* 0x0704E0 addq.w #$8, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 3)); /* 0x0704E2 lsl.w #$3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x0704E4 andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 3)); /* 0x0704E8 lsr.w #$3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x0704EA andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x0704EE add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x0704F0 move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(0u - (uint8_t)r->d[0]));  /* 0x0704F4 neg.b d0 */
    r->a[7] += 4u; return 0;                                        /* 0x0704F6 rts */
L_0704F8:
    r->d[1] = 0x00000010u;                                          /* 0x0704F8 moveq #$10, d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[1])); /* 0x0704FA add.w d1, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[1])); /* 0x0704FC add.w d1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x0704FE add.w d3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x070500 add.w d3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x070502 andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 4)); /* 0x070506 lsr.w #$4, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x070508 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x07050C add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x07050E move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(0u - (uint8_t)r->d[0]));  /* 0x070512 neg.b d0 */
    r->a[7] += 4u; return 0;                                        /* 0x070514 rts */
L_070516:
    r->d[1] = 0x00000020u;                                          /* 0x070516 moveq #$20, d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[1])); /* 0x070518 add.w d1, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[1])); /* 0x07051A add.w d1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x07051C add.w d3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x07051E andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 5)); /* 0x070522 lsr.w #$5, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x070524 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x070528 add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x07052A move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(0u - (uint8_t)r->d[0]));  /* 0x07052E neg.b d0 */
    r->a[7] += 4u; return 0;                                        /* 0x070530 rts */
L_070532:
    r->d[2] = set_word(r->d[2], (uint16_t)(0u - (uint16_t)r->d[2])); /* 0x070532 neg.w d2 */
    if ((uint16_t)r->d[3] >= (uint16_t)r->d[2]) goto L_07053C;      /* 0x070534..0x070536 cmp.w d2, d3 ; bcc.b $7053c */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); goto L_07053E;  /* 0x070538 move.w d2, d0 ; 0x07053A bra.b $7053e */
L_07053C:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                 /* 0x07053C move.w d3, d0 */
L_07053E:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0020u)); /* 0x07053E addi.w #$20, d0 */
    if ((uint16_t)r->d[0] >= 0x1000u) goto L_0703CE;                /* 0x070542..0x070546 cmpi.w #$1000, d0 ; bcc.w $703ce */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 6)); /* 0x07054A lsr.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x07054C add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00070556u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x07054E move.w $70556(pc, d0.w), d0 */
    switch (0x070556u + (uint32_t)(int32_t)(int16_t)r->d[0]) {      /* 0x070552 jmp $70556(pc, d0.w) */
    case 0x0705D6u: goto L_0705D6;
    case 0x0705E6u: goto L_0705E6;
    case 0x070600u: goto L_070600;
    case 0x07061Cu: goto L_07061C;
    case 0x070638u: goto L_070638;
    case 0x070654u: goto L_070654;
    case 0x070674u: goto L_070674;
    default: return -1;
    }
    /* DATA 0x070556-0x0705D5: 64 word offsets of the jmp at 0x070552 (index = (max + 0x20) >> 6, below 0x1000 >> 6) */
L_0705D6:
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 6)); /* 0x0705D6 lsl.w #$6, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x0705D8 add.w d3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2])); /* 0x0705DA add.w d2, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x0705DC move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] + 0x80u)); /* 0x0705E0 addi.b #$80, d0 */
    r->a[7] += 4u; return 0;                                        /* 0x0705E4 rts */
L_0705E6:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0001u)); /* 0x0705E6 addq.w #$1, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x0705E8 addq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 6)); /* 0x0705EA lsl.w #$6, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x0705EC andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x0705F0 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x0705F4 add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x0705F6 move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] + 0x80u)); /* 0x0705FA addi.b #$80, d0 */
    r->a[7] += 4u; return 0;                                        /* 0x0705FE rts */
L_070600:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0002u)); /* 0x070600 addq.w #$2, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0002u)); /* 0x070602 addq.w #$2, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 5)); /* 0x070604 lsl.w #$5, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x070606 andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 1)); /* 0x07060A lsr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x07060C andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x070610 add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x070612 move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] + 0x80u)); /* 0x070616 addi.b #$80, d0 */
    r->a[7] += 4u; return 0;                                        /* 0x07061A rts */
L_07061C:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0004u)); /* 0x07061C addq.w #$4, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0004u)); /* 0x07061E addq.w #$4, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 4)); /* 0x070620 lsl.w #$4, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x070622 andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 2)); /* 0x070626 lsr.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x070628 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x07062C add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x07062E move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] + 0x80u)); /* 0x070632 addi.b #$80, d0 */
    r->a[7] += 4u; return 0;                                        /* 0x070636 rts */
L_070638:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0008u)); /* 0x070638 addq.w #$8, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0008u)); /* 0x07063A addq.w #$8, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 3)); /* 0x07063C lsl.w #$3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x07063E andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 3)); /* 0x070642 lsr.w #$3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x070644 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x070648 add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x07064A move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] + 0x80u)); /* 0x07064E addi.b #$80, d0 */
    r->a[7] += 4u; return 0;                                        /* 0x070652 rts */
L_070654:
    r->d[1] = 0x00000010u;                                          /* 0x070654 moveq #$10, d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[1])); /* 0x070656 add.w d1, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[1])); /* 0x070658 add.w d1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x07065A add.w d3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x07065C add.w d3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x07065E andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 4)); /* 0x070662 lsr.w #$4, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x070664 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x070668 add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x07066A move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] + 0x80u)); /* 0x07066E addi.b #$80, d0 */
    r->a[7] += 4u; return 0;                                        /* 0x070672 rts */
L_070674:
    r->d[1] = 0x00000020u;                                          /* 0x070674 moveq #$20, d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[1])); /* 0x070676 add.w d1, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[1])); /* 0x070678 add.w d1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x07067A add.w d3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x07067C andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 5)); /* 0x070680 lsr.w #$5, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x070682 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x070686 add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x070688 move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] + 0x80u)); /* 0x07068C addi.b #$80, d0 */
    r->a[7] += 4u; return 0;                                        /* 0x070690 rts */
L_070692:
    r->d[3] = set_word(r->d[3], (uint16_t)(0u - (uint16_t)r->d[3])); /* 0x070692 neg.w d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[0])); /* 0x070694 sub.w d0, d2 */
    if ((int16_t)(uint16_t)r->d[2] >= 0) goto L_070808;             /* 0x070696 bpl.w $70808 */
    r->d[2] = set_word(r->d[2], (uint16_t)(0u - (uint16_t)r->d[2])); /* 0x07069A neg.w d2 */
    if ((uint16_t)r->d[3] >= (uint16_t)r->d[2]) goto L_0706A4;      /* 0x07069C..0x07069E cmp.w d2, d3 ; bcc.b $706a4 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); goto L_0706A6;  /* 0x0706A0 move.w d2, d0 ; 0x0706A2 bra.b $706a6 */
L_0706A4:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                 /* 0x0706A4 move.w d3, d0 */
L_0706A6:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0020u)); /* 0x0706A6 addi.w #$20, d0 */
    if ((uint16_t)r->d[0] >= 0x1000u) goto L_0703CE;                /* 0x0706AA..0x0706AE cmpi.w #$1000, d0 ; bcc.w $703ce */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 6)); /* 0x0706B2 lsr.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0706B4 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x000706BEu + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x0706B6 move.w $706be(pc, d0.w), d0 */
    switch (0x0706BEu + (uint32_t)(int32_t)(int16_t)r->d[0]) {      /* 0x0706BA jmp $706be(pc, d0.w) */
    case 0x07073Eu: goto L_07073E;
    case 0x070750u: goto L_070750;
    case 0x07076Cu: goto L_07076C;
    case 0x07078Au: goto L_07078A;
    case 0x0707A8u: goto L_0707A8;
    case 0x0707C6u: goto L_0707C6;
    case 0x0707E8u: goto L_0707E8;
    default: return -1;
    }
    /* DATA 0x0706BE-0x07073D: 64 word offsets of the jmp at 0x0706BA (index = (max + 0x20) >> 6, below 0x1000 >> 6) */
L_07073E:
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 6)); /* 0x07073E lsl.w #$6, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x070740 add.w d3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2])); /* 0x070742 add.w d2, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x070744 move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] + 0x80u)); /* 0x070748 addi.b #$80, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(0u - (uint8_t)r->d[0]));  /* 0x07074C neg.b d0 */
    r->a[7] += 4u; return 0;                                        /* 0x07074E rts */
L_070750:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0001u)); /* 0x070750 addq.w #$1, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x070752 addq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 6)); /* 0x070754 lsl.w #$6, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x070756 andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x07075A andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x07075E add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x070760 move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] + 0x80u)); /* 0x070764 addi.b #$80, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(0u - (uint8_t)r->d[0]));  /* 0x070768 neg.b d0 */
    r->a[7] += 4u; return 0;                                        /* 0x07076A rts */
L_07076C:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0002u)); /* 0x07076C addq.w #$2, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0002u)); /* 0x07076E addq.w #$2, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 5)); /* 0x070770 lsl.w #$5, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x070772 andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 1)); /* 0x070776 lsr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x070778 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x07077C add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x07077E move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] + 0x80u)); /* 0x070782 addi.b #$80, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(0u - (uint8_t)r->d[0]));  /* 0x070786 neg.b d0 */
    r->a[7] += 4u; return 0;                                        /* 0x070788 rts */
L_07078A:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0004u)); /* 0x07078A addq.w #$4, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0004u)); /* 0x07078C addq.w #$4, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 4)); /* 0x07078E lsl.w #$4, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x070790 andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 2)); /* 0x070794 lsr.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x070796 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x07079A add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x07079C move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] + 0x80u)); /* 0x0707A0 addi.b #$80, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(0u - (uint8_t)r->d[0]));  /* 0x0707A4 neg.b d0 */
    r->a[7] += 4u; return 0;                                        /* 0x0707A6 rts */
L_0707A8:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0008u)); /* 0x0707A8 addq.w #$8, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0008u)); /* 0x0707AA addq.w #$8, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 3)); /* 0x0707AC lsl.w #$3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x0707AE andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 3)); /* 0x0707B2 lsr.w #$3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x0707B4 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x0707B8 add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x0707BA move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] + 0x80u)); /* 0x0707BE addi.b #$80, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(0u - (uint8_t)r->d[0]));  /* 0x0707C2 neg.b d0 */
    r->a[7] += 4u; return 0;                                        /* 0x0707C4 rts */
L_0707C6:
    r->d[1] = 0x00000010u;                                          /* 0x0707C6 moveq #$10, d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[1])); /* 0x0707C8 add.w d1, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[1])); /* 0x0707CA add.w d1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x0707CC add.w d3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x0707CE add.w d3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x0707D0 andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 4)); /* 0x0707D4 lsr.w #$4, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x0707D6 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x0707DA add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x0707DC move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] + 0x80u)); /* 0x0707E0 addi.b #$80, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(0u - (uint8_t)r->d[0]));  /* 0x0707E4 neg.b d0 */
    r->a[7] += 4u; return 0;                                        /* 0x0707E6 rts */
L_0707E8:
    r->d[1] = 0x00000020u;                                          /* 0x0707E8 moveq #$20, d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[1])); /* 0x0707EA add.w d1, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[1])); /* 0x0707EC add.w d1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x0707EE add.w d3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x0707F0 andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 5)); /* 0x0707F4 lsr.w #$5, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x0707F6 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x0707FA add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x0707FC move.b (a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] + 0x80u)); /* 0x070800 addi.b #$80, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(0u - (uint8_t)r->d[0]));  /* 0x070804 neg.b d0 */
    r->a[7] += 4u; return 0;                                        /* 0x070806 rts */
L_070808:
    if ((uint16_t)r->d[3] >= (uint16_t)r->d[2]) goto L_070810;      /* 0x070808..0x07080A cmp.w d2, d3 ; bcc.b $70810 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); goto L_070812;  /* 0x07080C move.w d2, d0 ; 0x07080E bra.b $70812 */
L_070810:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                 /* 0x070810 move.w d3, d0 */
L_070812:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0020u)); /* 0x070812 addi.w #$20, d0 */
    if ((uint16_t)r->d[0] >= 0x1000u) goto L_0703CE;                /* 0x070816..0x07081A cmpi.w #$1000, d0 ; bcc.w $703ce */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 6)); /* 0x07081E lsr.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x070820 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0007082Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x070822 move.w $7082a(pc, d0.w), d0 */
    switch (0x07082Au + (uint32_t)(int32_t)(int16_t)r->d[0]) {      /* 0x070826 jmp $7082a(pc, d0.w) */
    case 0x0708AAu: goto L_0708AA;
    case 0x0708B6u: goto L_0708B6;
    case 0x0708CCu: goto L_0708CC;
    case 0x0708E4u: goto L_0708E4;
    case 0x0708FCu: goto L_0708FC;
    case 0x070914u: goto L_070914;
    case 0x070930u: goto L_070930;
    default: return -1;
    }
    /* DATA 0x07082A-0x0708A9: 64 word offsets of the jmp at 0x070826 (index = (max + 0x20) >> 6, below 0x1000 >> 6) */
L_0708AA:
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 6)); /* 0x0708AA lsl.w #$6, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x0708AC add.w d3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2])); /* 0x0708AE add.w d2, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x0708B0 move.b (a0, d2.w), d0 */
    r->a[7] += 4u; return 0;                                        /* 0x0708B4 rts */
L_0708B6:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0001u)); /* 0x0708B6 addq.w #$1, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x0708B8 addq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 6)); /* 0x0708BA lsl.w #$6, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x0708BC andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x0708C0 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x0708C4 add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x0708C6 move.b (a0, d2.w), d0 */
    r->a[7] += 4u; return 0;                                        /* 0x0708CA rts */
L_0708CC:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0002u)); /* 0x0708CC addq.w #$2, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0002u)); /* 0x0708CE addq.w #$2, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 5)); /* 0x0708D0 lsl.w #$5, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x0708D2 andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 1)); /* 0x0708D6 lsr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x0708D8 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x0708DC add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x0708DE move.b (a0, d2.w), d0 */
    r->a[7] += 4u; return 0;                                        /* 0x0708E2 rts */
L_0708E4:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0004u)); /* 0x0708E4 addq.w #$4, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0004u)); /* 0x0708E6 addq.w #$4, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 4)); /* 0x0708E8 lsl.w #$4, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x0708EA andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 2)); /* 0x0708EE lsr.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x0708F0 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x0708F4 add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x0708F6 move.b (a0, d2.w), d0 */
    r->a[7] += 4u; return 0;                                        /* 0x0708FA rts */
L_0708FC:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0008u)); /* 0x0708FC addq.w #$8, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0008u)); /* 0x0708FE addq.w #$8, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 3)); /* 0x070900 lsl.w #$3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x070902 andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 3)); /* 0x070906 lsr.w #$3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x070908 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x07090C add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x07090E move.b (a0, d2.w), d0 */
    r->a[7] += 4u; return 0;                                        /* 0x070912 rts */
L_070914:
    r->d[1] = 0x00000010u;                                          /* 0x070914 moveq #$10, d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[1])); /* 0x070916 add.w d1, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[1])); /* 0x070918 add.w d1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x07091A add.w d3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x07091C add.w d3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x07091E andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 4)); /* 0x070922 lsr.w #$4, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x070924 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x070928 add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x07092A move.b (a0, d2.w), d0 */
    r->a[7] += 4u; return 0;                                        /* 0x07092E rts */
L_070930:
    r->d[1] = 0x00000020u;                                          /* 0x070930 moveq #$20, d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[1])); /* 0x070932 add.w d1, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[1])); /* 0x070934 add.w d1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x070936 add.w d3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x070938 andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 5)); /* 0x07093C lsr.w #$5, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x07093E andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x070942 add.w d3, d2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2])); /* 0x070944 move.b (a0, d2.w), d0 */
    r->a[7] += 4u; return 0;                                        /* 0x070948 rts */

}
