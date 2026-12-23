/* ROM 0x013A8E: fighter state dispatcher: clear A2+0x1A and bit 2 of A2+1, then dispatch A2+0x58 via PC-relative jump table 0x013AA6. */
#include "kk_auto.h"

int Kk_013A8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t st, disp;
    uint32_t target;

    if (r->pc == 0x013A98u) goto L_013A98;                         /* the states come back here (bra/bpl) */

    wr16(m, a2 + 0x1Au, 0u);                                       /* 0x013A8E clr.w $1a(a2) */
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x04u));          /* 0x013A92 bclr.b #$2,$1(a2) */
L_013A98:
    st = rd16(m, a2 + 0x58u);                                      /* 0x013A98 move.w $58(a2),d0 */
    st = (uint16_t)(st + st);                                      /* 0x013A9C add.w d0,d0 */
    disp = rd16(m, 0x00013AA6u + (uint32_t)(int32_t)(int16_t)st);  /* 0x013A9E move.w $13aa6(pc,d0.w),d0 */
    r->d[0] = set_word(r->d[0], disp);
    target = (uint32_t)(0x00013AA6 + (int32_t)(int16_t)disp);      /* 0x013AA2 jmp $13aa6(pc,d0.w) */

    r->pc = target;
    switch (target) {                                              /* the 69 states of the table 0x013AA6-0x013B2F */
    case 0x013B34u: return Kk_013B34(m, r);
    case 0x013B38u: return Kk_013B38(m, r);
    case 0x013B3Cu: return Kk_013B3C(m, r);
    case 0x013B40u: return Kk_013B40(m, r);
    case 0x013BB0u: return Kk_013BB0(m, r);
    case 0x013BC6u: return Kk_013BC6(m, r);
    case 0x013BDCu: return Kk_013BDC(m, r);
    case 0x013BF2u: return Kk_013BF2(m, r);
    case 0x013C46u: return Kk_013BF2(m, r);
    case 0x013CB2u: return Kk_013CB2(m, r);
    case 0x013D30u: return Kk_013D30(m, r);
    case 0x013D96u: return Kk_013D96(m, r);
    case 0x013DFCu: return Kk_013DFC(m, r);
    case 0x013E2Eu: return Kk_013E2E(m, r);
    case 0x013E60u: return Kk_013E60(m, r);
    case 0x013EA4u: return Kk_013EA4(m, r);
    case 0x013EE8u: return Kk_013EA4(m, r);
    case 0x013F2Cu: return Kk_013F2C(m, r);
    case 0x013F74u: return Kk_013F74(m, r);
    case 0x013FBCu: r->pc = 0x013CB2u; return Kk_013CB2(m, r);  /* the same test of bit 7 of (a2) as at 0x013CB2 */
    case 0x014016u: return Kk_014016(m, r);
    case 0x014070u: return Kk_014016(m, r);
    case 0x0140CAu: return Kk_0140CA(m, r);
    case 0x014114u: return Kk_0140CA(m, r);
    case 0x014176u: return Kk_014176(m, r);
    case 0x0141EAu: return Kk_0141EA(m, r);
    case 0x014246u: return Kk_014246(m, r);
    case 0x0142A2u: return Kk_014246(m, r);
    case 0x0142D4u: return Kk_0142D4(m, r);
    case 0x014306u: return Kk_014306(m, r);
    case 0x01434Au: return Kk_014306(m, r);
    case 0x01438Eu: return Kk_014306(m, r);
    case 0x014450u: return Kk_014306(m, r);
    case 0x014482u: return Kk_014306(m, r);
    case 0x0144B4u: return Kk_0144B4(m, r);
    case 0x0144F8u: return Kk_0144F8(m, r);
    case 0x01453Cu: return Kk_01453C(m, r);
    case 0x0145B6u: return Kk_01453C(m, r);
    case 0x0145E0u: return Kk_01453C(m, r);
    case 0x01460Au: return Kk_01453C(m, r);
    case 0x01461Eu: return Kk_01453C(m, r);
    case 0x0145AEu: return Kk_01453C(m, r);
    case 0x0145B2u: return Kk_01453C(m, r);
    case 0x0146C6u: return Kk_0146C6(m, r);
    case 0x0146CAu: return Kk_0146CA(m, r);
    case 0x01464Au: return Kk_01464A(m, r);
    case 0x014A40u: return Kk_014A40(m, r);
    case 0x014A4Au: return Kk_014A4A(m, r);
    case 0x014A54u: return Kk_014A54(m, r);
    case 0x014A5Eu: return Kk_014A5E(m, r);
    case 0x014A68u: return Kk_014A68(m, r);
    case 0x014B44u: return Kk_014B44(m, r);
    case 0x014B5Eu: return Kk_014B5E(m, r);
    case 0x014B78u: return Kk_014B5E(m, r);
    case 0x014B92u: return Kk_014B92(m, r);
    case 0x014BACu: return Kk_014B92(m, r);
    case 0x014CDAu: return Kk_014CDA(m, r);
    case 0x014CE2u: return Kk_014CE2(m, r);
    case 0x014CEAu: return Kk_014CEA(m, r);
    case 0x014CF2u: return Kk_014CF2(m, r);
    case 0x014CFAu: return Kk_014CFA(m, r);
    case 0x014EECu: return Kk_014EEC(m, r);
    case 0x014F04u: return Kk_014F04(m, r);
    case 0x014F1Cu: return Kk_014F04(m, r);
    case 0x014F34u: return Kk_014F04(m, r);
    case 0x014F4Cu: return Kk_014F04(m, r);
    case 0x014E68u: return Kk_014E68(m, r);
    case 0x01508Cu: return Kk_01508C(m, r);
    case 0x013B30u: return Kk_013B30(m, r);
    default:
        return -1;                                                 /* no such state */
    }
}
