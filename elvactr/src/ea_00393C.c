/* ROM 0x00393C: create one object from the spawn record staged at A5-0x60C0
 * (type), -0x60C6 (x), -0x60C4 (y), -0x60C2 (id): take an object block from
 * the pool at A5-0x60EE (0x39C0), attach an anim block from the A5-0xAE8 free
 * list (0xA68FE), link the object into the A5-0x60E2 list, copy the staged
 * words, and run the per-type initialiser picked from the 0xA6352 pointer
 * table by (id-1)&0xFF. D0 = the new object, 0 when a pool ran dry. */
#include "ea_auto.h"

/* 0x004D70-style object prologue shared by the initialisers: 0x003A4A installs
 * the four handler slots, arms +0x20 at +0x34 and the 0x3A7A script loop, then
 * rts's back to the caller of the initialiser. */
static void s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);            /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);            /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);            /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);            /* 0x003A62 */
    r->a[0] = a4 + 0x0034u;                        /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x003A6E move.l a0,$20(a4) */
    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                                 /* 0x003A78 rts */
}

/* 0x0B9E32: type 0x37 initialiser. */
static void s_b9e32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t f = (uint16_t)(rd16(m, a4 + 0x005Eu) & ~0x4000u); /* bfclr $5e{1:1} */

    wr16(m, a4 + 0x005Eu, f);                      /* 0x0B9E32 */
    wr16(m, a4 + 0x0090u, 0u);                     /* 0x0B9E38 clr.w $90(a4) */
    wr16(m, a4 + 0x0056u, 0u);                     /* 0x0B9E3C */
    wr32(m, a4 + 0x001Cu, 0x000B9FBAu);            /* 0x0B9E42 */
    s_3a4a(m, r);                                  /* 0x0B9E4A jmp $3a4a.l */
}

/* 0x16AC14: type 0x79 initialiser. */
static void s_16ac14(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x001Cu, 0x0016AC58u);       /* 0x16AC14 */
    s_3a4a(m, r);                                  /* 0x16AC1C jmp $3a4a.w */
}

/* ROM 0x1641B0: type-0x17 initialiser -- 0x003A4A-table entry picked by
 * ((id - 1) & 0xFF) for the id 0x0118 this routine stages. */
static void s_1641b0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a5 + 0x4DF0u);               /* 0x1641B0 */
    uint32_t a0;

    if (d0 != 0x004077BEu)                             /* 0x1641B4 beq $1641c4 */
        wr16(m, a4 + 0x00CCu, 1u);                     /* 0x1641BE */

    if (rd16(m, a5 + 0x4DEEu) == 0u) {                 /* 0x1641C4 tst.w ; bne */
        wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) - 0x0Eu)); /* 0x1641CC */
        wr16(m, a4 + 0x0052u, 0x001Eu);                /* 0x1641D2 */
        wr8(m, a4 + 0x00ADu, (uint8_t)(rd8(m, a4 + 0x00ADu) | 0x01u)); /* 0x1641D8 bset */
    } else {
        wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) + 0x0Eu)); /* 0x1641E2 */
        wr16(m, a4 + 0x0052u, 0xFFE0u);                /* 0x1641E8 */
        wr8(m, a4 + 0x00ADu, (uint8_t)(rd8(m, a4 + 0x00ADu) & 0xFEu)); /* 0x1641EE bclr */
    }

    wr16(m, a4 + 0x005Eu, 0u);                         /* 0x1641F4 */
    wr16(m, a4 + 0x004Eu, 2u);                         /* 0x1641F8 */
    push_long(m, r, 0x164204u);                        /* 0x1641FE jsr $a6954 */
    (void)Ea_0A6954(m, r);
    wr32(m, a4 + 0x0004u, 0u);                         /* 0x164204 */

    if (rd16(m, a5 + 0x4DECu) != 0u) {                 /* 0x16420C tst.w ; beq */
        wr16(m, a4 + 0x0054u, 0x0020u);                /* 0x164214 */
        wr16(m, a4 + 0x004Au, (uint16_t)(rd16(m, a4 + 0x004Au) - 8u)); /* 0x16421A */
        wr32(m, a4 + 0x001Cu, 0x0016438Au);            /* 0x164220 */
    } else {
        wr16(m, a4 + 0x0054u, 0u);                     /* 0x164236 */
        wr16(m, a4 + 0x004Au, (uint16_t)(rd16(m, a4 + 0x004Au) + 0x0Au)); /* 0x16423C */
        wr32(m, a4 + 0x001Cu, 0x00164350u);            /* 0x164242 */
    }
    a0 = a4 + 0x0034u;                                 /* 0x164228 / 0x16424A */
    wr32(m, a4 + 0x0020u, a0);
    wr16(m, a4 + 0x0044u, 0u);                         /* 0x164230 / 0x164252 */

    s_3a4a(m, r);                                      /* 0x164256 jmp $3a4a.l */
    r->a[0] = a0;
}

/* 0x16F0EA: type 0x173 initialiser. */
static void s_16f0ea(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x001Cu, 0x0016F8F2u);       /* 0x16F0EA */
    s_3a4a(m, r);                                  /* 0x16F0F2 jmp $3a4a.w */
}

/* 0x16F126: type 0x186 initialiser. */
static void s_16f126(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x001Cu, 0x0016FB26u);       /* 0x16F126 */
    s_3a4a(m, r);                                  /* 0x16F12E jmp $3a4a.w */
}

int Ea_00393C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d1, a4;
    uint16_t type;

    /* 0x00393C movem.l d1-d2/a0-a2/a4,-(a7) */
    r->a[7] -= 24u;
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);
    wr32(m, r->a[7] + 20u, r->a[4]);

    push_long(m, r, 0x003944u);                    /* 0x003940 bsr.w $39c0 */
    if (Ea_0039C0(m, r) < 0) return -1;
    push_long(m, r, r->d[0]);                      /* 0x003944 movem.l d0,-(a7) */

    if (r->d[0] != 0u) {                           /* 0x003948 tst.l d0 ; beq.b $39b6 */
        push_long(m, r, 0x003952u);                /* 0x00394C jsr $a68fe.l */
        if (Ea_0A68FE(m, r) < 0) return -1;
        if (r->d[0] != 0u) {                       /* 0x003952 tst.l d0 ; beq.b $39b6 */
            a4 = r->a[4];
            /* 0x003956 addq.w #$1,-$60f0(a5) */
            wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) + 1u));
            wr32(m, a4 + 0x0038u, 0u);             /* 0x00395A */
            /* 0x003962 move.l -$60e2(a5),d1 ; 0x003966 bne.b $396c */
            d1 = rd32(m, a5 - 0x60E2u);
            r->d[1] = d1;
            if (d1 == 0u)
                wr32(m, a5 - 0x60E6u, a4);         /* 0x003968 */
            wr32(m, a5 - 0x60E2u, a4);             /* 0x00396C */
            wr32(m, a4 + 0x0034u, d1);             /* 0x003970 */
            if (d1 != 0u) {                        /* 0x003974 beq.b $397c */
                r->a[0] = d1;                      /* 0x003976 movea.l d1,a0 */
                wr32(m, d1 + 0x0038u, a4);         /* 0x003978 */
            }
            wr16(m, a4 + 0x005Cu, rd16(m, a5 - 0x60C0u)); /* 0x00397C */
            wr16(m, a4 + 0x00D2u, rd16(m, a5 + 0x1BACu)); /* 0x003982 */
            wr16(m, a4 + 0x0046u, rd16(m, a5 - 0x60C6u)); /* 0x003988 */
            wr16(m, a4 + 0x004Au, rd16(m, a5 - 0x60C4u)); /* 0x00398E */

            /* 0x003994 move.w -$60c2(a5),d1 ; 0x003998 move.w d1,$5a(a4) */
            type = rd16(m, a5 - 0x60C2u);
            d1 = set_word(r->d[1], type);
            r->d[1] = d1;
            wr16(m, a4 + 0x005Au, (uint16_t)d1);
            /* 0x00399C subq.w #$1,d1 ; 0x00399E andi.w #$ff,d1 */
            d1 = set_word(d1, (uint16_t)(((uint16_t)d1 - 1u) & 0x00FFu));
            r->d[1] = d1;
            /* 0x0039A2 lea.l $a6352.l,a0 ; 0x0039A8 movea.l (a0,d1.w*4),a1 */
            r->a[0] = 0x000A6352u;
            r->a[1] = rd32(m, 0x000A6352u + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 4u);
            /* 0x0039AC movem.l d0,-(a7) ; 0x0039B0 jsr (a1) ; 0x0039B2 movem.l (a7)+,d0 */
            push_long(m, r, r->d[0]);
            push_long(m, r, 0x0039B2u);
            switch (r->a[1]) {
            case 0x0B9E32u: s_b9e32(m, r); break;
            case 0x0BC09Cu: if (Ea_0BC09C(m, r) < 0) return -1; break;
            case 0x0BC23Au: if (Ea_0BC23A(m, r) < 0) return -1; break;
            case 0x0BCA58u: if (Ea_0BCA58(m, r) < 0) return -1; break;
            case 0x15376Cu: if (Ea_15376C(m, r) < 0) return -1; break;
            case 0x1537D8u: if (Ea_1537D8(m, r) < 0) return -1; break;
            case 0x154374u: if (Ea_154374(m, r) < 0) return -1; break;
            case 0x154A1Au: if (Ea_154A1A(m, r) < 0) return -1; break;
            case 0x154A3Au: if (Ea_154A3A(m, r) < 0) return -1; break;
            case 0x154F02u: if (Ea_154F02(m, r) < 0) return -1; break;
            case 0x15651Au: if (Ea_15651A(m, r) < 0) return -1; break;
            case 0x1569FCu: if (Ea_1569FC(m, r) < 0) return -1; break;
            case 0x156E3Cu: if (Ea_156E3C(m, r) < 0) return -1; break;
            case 0x156E5Eu: if (Ea_156E5E(m, r) < 0) return -1; break;
            case 0x1578F6u: if (Ea_1578F6(m, r) < 0) return -1; break;
            case 0x157952u: if (Ea_157952(m, r) < 0) return -1; break;
            case 0x157C56u: if (Ea_157C56(m, r) < 0) return -1; break;
            case 0x157FFCu:
                if (Ea_157FFC(m, r) < 0) return -1;
                s_3a4a(m, r);                      /* 0x15803C jmp $3a4a.l */
                break;
            case 0x158724u: if (Ea_158724(m, r) < 0) return -1; break;
            case 0x15AC68u: if (Ea_15AC68(m, r) < 0) return -1; break;
            case 0x15BD08u: if (Ea_15BD08(m, r) < 0) return -1; break;
            case 0x15C126u:
                if (Ea_15C126(m, r) < 0) return -1;
                /* 0x15C13A bra.b $15c166 .. 0x15C182 jmp $3a4a.l */
                wr16(m, r->a[4] + 0x5Eu, 0u);
                wr16(m, r->a[4] + 0x4Eu, 3u);
                wr16(m, r->a[4] + 0x56u, 1u);
                wr16(m, r->a[4] + 0x52u, 0u);
                wr16(m, r->a[4] + 0x54u, 2u);
                s_3a4a(m, r);
                break;
            case 0x15C13Cu: if (Ea_15C13C(m, r) < 0) return -1; break;
            case 0x15CE4Au: if (Ea_15CE4A(m, r) < 0) return -1; break;
            case 0x15CE84u: if (Ea_15CE84(m, r) < 0) return -1; break;
            case 0x15CEF8u: if (Ea_15CEF8(m, r) < 0) return -1; break;
            case 0x15D904u: if (Ea_15D904(m, r) < 0) return -1; break;
            case 0x15DA7Cu: if (Ea_15DA7C(m, r) < 0) return -1; break;
            case 0x15DA8Au: if (Ea_15DA8A(m, r) < 0) return -1; break;
            case 0x15F666u: if (Ea_15F666(m, r) < 0) return -1; break;
            case 0x15F6DEu: if (Ea_15F6DE(m, r) < 0) return -1; break;
            case 0x15F76Cu: if (Ea_15F76C(m, r) < 0) return -1; break;
            case 0x15F808u: if (Ea_15F808(m, r) < 0) return -1; break;
            case 0x167C42u: if (Ea_167C42(m, r) < 0) return -1; break;
            case 0x167C48u: if (Ea_167C48(m, r) < 0) return -1; break;
            case 0x167C6Cu: if (Ea_167C6C(m, r) < 0) return -1; break;
            case 0x167C72u:
                if (Ea_167C72(m, r) < 0) return -1;
                s_3a4a(m, r);                      /* 0x167CE6 jmp $3a4a.l */
                break;
            case 0x1641B0u: s_1641b0(m, r); break;
            case 0x16AC14u: s_16ac14(m, r); break;
            case 0x16F0EAu: s_16f0ea(m, r); break;
            case 0x16F126u: s_16f126(m, r); break;
            default: return -1;
            }
            r->d[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
    }

    r->d[0] = rd32(m, r->a[7]);                    /* 0x0039B6 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    /* 0x0039BA movem.l (a7)+,d1-d2/a0-a2/a4 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[4] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;                                /* 0x0039BE rts */
    return 0;
}
