/* ROM 0x0B0BE0: Tick an actor's hit, sector, and ground state and queue its sprite. */
#include "ea_auto.h"

/* cmp2.w (addr),Dn: signed bounds {lo.w at addr, hi.w at addr+2}; 1 = inside.
 * (The C flag of cmp2 is set when Dn < lo or Dn > hi, so bcs = outside.) */
static int inside_bounds(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr);
    int16_t hi = (int16_t)rd16(m, addr + 2u);
    return (int16_t)v >= lo && (int16_t)v <= hi;
}

/* 0x0BD546: probe the solid bitmap and the live object boxes. */
static int probe_solid(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint16_t x = (uint16_t)r->d[0], y = (uint16_t)r->d[1];
    push_word(m, r, y);
    push_word(m, r, x);
    push_long(m, r, 0x0BD54Cu);
    uint16_t col = (uint16_t)((int16_t)(x - rd16(m, a5 + 0x998u)) >> 2);
    uint16_t row = (uint16_t)((int16_t)(y - rd16(m, a5 + 0x99Au)) >> 1);
    r->d[0] = (uint32_t)(int32_t)(int16_t)x;
    r->d[1] = (uint32_t)(int32_t)(int16_t)y;
    r->a[7] = sp;
    if (col < rd16(m, a5 + 0x99Cu) && row < rd16(m, a5 + 0x99Eu)) {
        uint32_t table = rd32(m, a5 + 0x994u);
        r->a[0] = table + (int16_t)rd16(m, table + row * 2u);
        if (rd8(m, r->a[0] + col / 8u) & (0x80u >> (col & 7u))) {
            r->a[7] += 4u;
            return -1;
        }
    }
    int16_t count = (int16_t)rd16(m, 0x41B818u);
    r->d[0] = 0;
    if (count >= 0)
        push_movem(m, r, 0x0204u);
    for (int i = 0; i <= count; ++i) {
        r->a[0] = rd32(m, 0x41B81Cu + (unsigned)i * 4u);
        if (inside_bounds(m, r->a[0] + 0x34u, x)
            && inside_bounds(m, r->a[0] + 0x3Cu, y)) {
            r->d[0] = 1;
            break;
        }
        if (rd32(m, r->a[0] + 0x24u) && inside_bounds(m, r->a[0] + 0x24u, x)
            && inside_bounds(m, r->a[0] + 0x2Cu, y)) {
            r->d[0] = 2;
            break;
        }
    }
    r->a[7] = sp + 4u;
    return (int)r->d[0];
}

/* ROM 0x03706: derive the "volume" byte A5-0x7E18 from the master volume
 * A5-0x7F2A and the ramp state A5-0x7E1C/A5-0x7E1A. Saves D0. */
static void snd_vol(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x7F2Au);           /* 0x0370C */
    uint16_t vol = rd16(m, a5 - 0x7E1Au);

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {             /* 0x03710 tst.w ; beq */
        d0 = (uint16_t)(d0 - 0x0020u);             /* 0x03716 */
        if ((int16_t)d0 < 0) {                     /* 0x0371A bge */
            int16_t t = (int16_t)(d0 * vol);       /* 0x0371C muls.w */
            d0 = (uint16_t)(((uint16_t)(t >> 8)) + vol); /* 0x03720 asr.w #8 ; add.w */
        } else {
            d0 = vol;                              /* 0x0373C */
        }
    } else {
        d0 = (uint16_t)(d0 - 0x0020u);             /* 0x03728 */
        if ((int16_t)d0 > 0) {                     /* 0x0372C ble */
            int16_t t = (int16_t)(d0 * vol);
            d0 = (uint16_t)((uint16_t)(-(uint16_t)(t >> 8)) + vol); /* 0x03732 neg.w */
        } else {
            d0 = vol;
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)(d0 & 0x007Fu)); /* 0x03740/0x03744 */
}

/* One 0x2E8C command block: the first byte of the ROM's leading word is the
 * count, the rest is the payload; 0x2E8C copies count bytes into the DPRAM
 * ring at 0xC00000+D1. */
static void snd_blk(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                          uint8_t count, const uint8_t *bytes)
{
    uint32_t a2 = r->a[5] - 0x7E2Cu;
    unsigned i;

    wr8(m, a2, count);                             /* move.w #$ccNN,(a2)+ */
    for (i = 0; i + 1u < (unsigned)count && i < 8u; i++)
        wr8(m, a2 + 1u + i, bytes[i]);
    push_long(m, r, ret);
    Ea_002E8C(m, r);
}

/* ROM 0x002F3A: queue sound id (the word argument at 4(SP)) into the 1 KiB
 * DPRAM ring at 0xC00000. The record table at A5-0x7EB4 gives the sound
 * record; its first byte selects one of five handlers at 0x2F84 (+0x0A,
 * +0xA0, +0xF6, +0x19A, +0x1B0), which push command blocks through 0x2E8C
 * and write the per-voice shadow bytes at A5-0x7EAC/A5-0x6152. The ring index
 * at 0xC00480 becomes the new index doubled. Returns -1 for a handler this
 * file does not have. */
static int snd_2F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t id, off;
    int rc = 0;

    push_movem(m, r, 0x0707u);                     /* 0x002F3A d0-d2/a0-a2 */
    if (rd8(m, a5 - 0x7EB0u) != 0u)                /* 0x002F3E tst.b */
        goto restore;
    id = rd16(m, r->a[7] + 0x1Cu);                 /* 0x002F44 move.w 0x1c(a7),d0 */
    if ((int16_t)id < 0)                           /* 0x002F48 bmi */
        goto restore;
    if ((int16_t)id > (int16_t)rd16(m, 0x00008334u)) /* 0x002F4A cmp.w $8334.l */
        goto restore;
    {
        uint32_t a0, a1 = 0x00C00000u;             /* 0x002F54 lea.l $c00000.l,a1 */
        uint16_t d0;
        uint16_t d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x002F5A */

        a0 = rd32(m, rd32(m, a5 - 0x7EB4u)
                     + (uint32_t)((int32_t)(int16_t)id * 4)); /* 0x002F60/0x002F64 */
        d0 = (uint16_t)rd8(m, a0);                 /* 0x002F68 moveq/move.b (a0)+ */
        a0 += 1u;
        off = rd16(m, 0x00002F84u + (uint32_t)d0 * 2u); /* 0x002F6C */
        r->a[1] = a1;
        r->a[0] = a0;
        r->d[1] = set_word(r->d[1], d1);
        r->d[0] = set_word(r->d[0], off);

        switch (off) {
        case 0x000Au:                              /* 0x002F8E: voice on */
            d0 = (uint16_t)rd8(m, a0);
            if ((d0 & 0x0080u) == 0u) {            /* 0x002F92 bmi 0x2fd0 */
                uint8_t b[4];
                const uint8_t snd = (uint8_t)rd8(m, a0);
                wr8(m, a5 - 0x7EACu + d0, snd);    /* 0x002F98 */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x002FAAu, 3u, b);   /* 0x002F9C */
                wr16(m, a5 - 0x7E1Cu, 0u);         /* 0x002FAA */
                wr16(m, a5 - 0x7E1Au, 0u);         /* 0x002FAE */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FB2 */
                snd_vol(m, r);               /* 0x002FB8 bsr $3706 */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x002FCEu, 4u, b);   /* 0x002FBC */
            } else {                               /* 0x002FD0: voice off */
                uint8_t b[4];
                const uint8_t snd = (uint8_t)rd8(m, a0);
                d0 &= 0x007Fu;                     /* 0x002FD0 andi.b #$7f */
                wr8(m, a5 - 0x7EACu + d0, snd);    /* 0x002FD8 */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x002FECu, 3u, b);   /* 0x002FDE */
                wr16(m, a5 - 0x7E1Cu, 0u);         /* 0x002FEC */
                wr16(m, a5 - 0x7E1Au, 0u);         /* 0x002FF0 */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FF4 */
                snd_vol(m, r);               /* 0x002FFA */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x003010u, 4u, b);   /* 0x002FFE */
                b[1] = (uint8_t)d0;                /* 0x003018 move.b d2,(a2)+ */
                snd_blk(m, r, 0x003022u, 4u, b);   /* 0x003010 */
            }
            break;
        case 0x00A0u:                              /* 0x003024: voice on, cmd 0x88 */
        {
            uint8_t b[4];
            const uint8_t snd = (uint8_t)rd8(m, a0);
            d0 = (uint16_t)(snd & 0x7Fu);          /* 0x003028 */
            wr8(m, a5 - 0x7EACu + d0, snd);        /* 0x003030 */
            b[0] = 0x81u; b[1] = snd;
            snd_blk(m, r, 0x003042u, 3u, b);       /* 0x003034 */
            wr16(m, a5 - 0x7E1Cu, 0u);             /* 0x003042 */
            wr16(m, a5 - 0x7E1Au, 0u);             /* 0x003046 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x00304A */
            snd_vol(m, r);                   /* 0x003050 */
            b[0] = 0x86u; b[1] = snd;
            b[2] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x003066u, 4u, b);       /* 0x003054 */
            b[0] = 0x88u; b[1] = snd; b[2] = rd8(m, a0 + 2u);
            snd_blk(m, r, 0x003078u, 4u, b);       /* 0x003066 */
            break;
        }
        case 0x00F6u:                              /* 0x00307A: note on */
        {
            uint8_t b[6];
            uint32_t tbl2, tbl1;
            d0 = (uint16_t)(rd8(m, a0) - 1u);      /* 0x00307C subi.w #1 */
            d0 = (uint16_t)(d0 << 3);              /* 0x003082 asl.w #3 */
            d0 = (d0 & 0xFF00u) | (uint8_t)(d0 + rd8(m, a0 + 2u)); /* 0x003084 */
            tbl2 = a5 - 0x6152u + (uint32_t)((int32_t)(int16_t)d0 * 2);
            tbl1 = a5 - 0x6171u + (int16_t)d0;
            if (rd16(m, tbl2) != 0u) {             /* 0x003094 tst.w */
                uint8_t v = rd8(m, tbl1);
                if (v != 0u) {                     /* 0x00309C beq */
                    b[0] = 0x8Fu; b[1] = rd8(m, a0);
                    b[2] = rd8(m, a0 + 2u); b[3] = v;
                    snd_blk(m, r, 0x0030B8u, 5u, b); /* 0x0030A4 */
                }
            }
            b[0] = 0x8Du; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 3u);
            b[4] = rd8(m, a0 + 4u);
            snd_blk(m, r, 0x0030D2u, 6u, b);   /* 0x0030B8 */
            wr16(m, a5 - 0x7E1Cu, 0xFFFFu);        /* 0x0030D2 */
            wr16(m, a5 - 0x7E1Au, 0u);             /* 0x0030D8 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x0030DC */
            snd_vol(m, r);                   /* 0x0030E2 */
            b[0] = 0x8Eu; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 5u);
            b[4] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x003100u, 6u, b);   /* 0x0030E6 */
            wr8(m, tbl1, rd8(m, a0 + 5u));         /* 0x003102 move.b $5(a0),(a2) */
            {
                int16_t v = (int16_t)(int8_t)rd8(m, a0 + 6u); /* 0x00310A ext.w */
                if (v == 0)                        /* 0x003112 bne / 0x003114 */
                    v = 1;
                if (v > 0)                         /* 0x003110 bmi */
                    v = (int16_t)(v * 0x003Cu);    /* 0x003116 muls.w #$3c */
                wr16(m, tbl2, (uint16_t)v);        /* 0x00311A */
            }
            break;
        }
        case 0x019Au:                              /* 0x00311E: raw byte stream */
        {
            uint16_t n = (uint16_t)rd8(m, a0);     /* 0x003120 move.b (a0)+,d0 */
            uint16_t d1v = d1;
            a0 += 1u;
            for (;;) {                             /* 0x003124..0x00312E dbra */
                wr8(m, a1 + d1v, rd8(m, a0));
                a0 += 1u;
                d1v = (uint16_t)((d1v + 1u) & 0x03FFu);
                n = (uint16_t)(n - 1u);
                if ((int16_t)n == -1)
                    break;
            }
            r->a[0] = a0;
            r->d[1] = set_word(r->d[1], d1v);
            break;
        }
        case 0x01B0u:                              /* 0x003134: bare rts */
            break;
        default:
            rc = -1;                               /* handler not decompiled */
            break;
        }

        /* 0x002F78 add.w d1,d1 ; move.w d1,$480(a1). The sound-side DPRAM is
         * 8 bits wide and drops A1, so this one word write also lands at
         * +0x482: the captured image holds the index twice. */
        {
            uint16_t v = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
            wr16(m, a1 + 0x480u, v);
            wr16(m, a1 + 0x482u, v);
        }
    }
restore:
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x002F7E movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;                                /* the 24 saved + the word arg */
    return rc;
}

/* ---- 0x00004856: place the actor's 8-point box from its offset table ---- */
static void update_box(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 4u);                /* 0x004856 move.l $4(a4),d0 */
    uint16_t d0w, d1w;

    r->d[0] = a0;                                    /* the long load sets all of D0 */
    if (a0 == 0u) {
        r->a[7] += 4u;
        return;
    }
    r->a[0] = a0;                                    /* 0x00485A beq $48f4 */
    /* 0x004860 tst.w $ac(a4) ; bne $4876 */
    if (rd16(m, a4 + 0xACu) == 0u) {
        wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x86u));  /* 0x004866 */
        d0w = rd16(m, a4 + 0x70u);                 /* 0x00486C */
        d1w = rd16(m, a4 + 0x7Au);                 /* 0x004870 */
    } else {
        wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x88u));  /* 0x004876 */
        d0w = rd16(m, a4 + 0x72u);                 /* 0x00487C */
        d1w = rd16(m, a4 + 0x7Cu);                 /* 0x004880 */
    }
    wr16(m, a0 + 0x0u, d0w);                       /* 0x004884 */
    wr16(m, a0 + 0x2u, (uint16_t)(d0w + rd16(m, a4 + 0x76u))); /* 0x004886 */
    d0w = rd16(m, a4 + 0x74u);                     /* 0x00488E */
    wr16(m, a0 + 0x4u, d0w);                       /* 0x004892 */
    wr16(m, a0 + 0x6u, (uint16_t)(d0w + rd16(m, a4 + 0x78u))); /* 0x004896 */
    wr16(m, a0 + 0x8u, d1w);                       /* 0x00489E */
    wr16(m, a0 + 0xAu, (uint16_t)(d1w + rd16(m, a4 + 0x80u))); /* 0x0048A2 */
    d0w = rd16(m, a4 + 0x7Eu);                     /* 0x0048AA */
    wr16(m, a0 + 0xCu, d0w);                       /* 0x0048AE */
    wr16(m, a0 + 0xEu, (uint16_t)(d0w + rd16(m, a4 + 0x82u))); /* 0x0048B2 */
    wr16(m, a4 + 0xAAu, rd16(m, a4 + 0x8Au));      /* 0x0048BA */
    /* 0x0048C0 move.w $46(a4),d0 ; move.w $4a(a4),d1 ;
     * add.w $52(a4),d0 ; add.w $54(a4),d1 */
    d0w = (uint16_t)(rd16(m, a4 + 0x46u) + rd16(m, a4 + 0x52u));
    d1w = (uint16_t)(rd16(m, a4 + 0x4Au) + rd16(m, a4 + 0x54u));
    /* 0x0048D0..0x0048EA: the 8 box words become their relative corners */
    wr16(m, a0 + 0x0u, (uint16_t)(rd16(m, a0 + 0x0u) + d0w));
    wr16(m, a0 + 0x2u, (uint16_t)(rd16(m, a0 + 0x2u) + d0w));
    wr16(m, a0 + 0x4u, (uint16_t)(rd16(m, a0 + 0x4u) + d1w));
    wr16(m, a0 + 0x6u, (uint16_t)(rd16(m, a0 + 0x6u) + d1w));
    wr16(m, a0 + 0x8u, (uint16_t)(rd16(m, a0 + 0x8u) + d0w));
    wr16(m, a0 + 0xAu, (uint16_t)(rd16(m, a0 + 0xAu) + d0w));
    wr16(m, a0 + 0xCu, (uint16_t)(rd16(m, a0 + 0xCu) + d1w));
    wr16(m, a0 + 0xEu, (uint16_t)(rd16(m, a0 + 0xEu) + d1w));
    wr8(m, a0 + 0x13u, 1u);                        /* 0x0048EE */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;
}

/* 0x003FEA, 0x003FF4–0x00406E, 0x003FB6 */
static int queue_actor(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    push_long(m, r, 0x003FEEu);
    if (rd16(m, obj + 0xB4u) == 0) {
        uint32_t shape = rd32(m, obj + 8u);
        r->a[1] = shape;
        uint16_t h = (uint16_t)((rd16(m, shape) + 1u) << 4);
        uint16_t w = (uint16_t)((rd16(m, shape + 2u) + 1u) << 3);
        uint16_t x = (uint16_t)(rd16(m, obj + 0x46u) + rd16(m, obj + 0x52u)
                              - rd16(m, a5 + 0x1BC4u) - w);
        uint16_t y = (uint16_t)(rd16(m, obj + 0x4Au) + rd16(m, obj + 0x54u)
                              - rd16(m, a5 + 0x1BC6u) - h);
        r->d[0] = set_word(r->d[0], x);
        r->d[1] = set_word(r->d[1], y);
        r->d[3] = set_word(r->d[3], h);
        unsigned queue = rd16(m, obj + 0x4Eu) & 7u;
        r->d[2] = set_word(r->d[2], (uint16_t)queue);
        uint32_t count = a5 + 0x1CF0u + queue * 2u;
        r->a[2] = count;
        uint16_t available = rd16(m, count);
        if (available != 0) {
            wr16(m, count, (uint16_t)(available - 1u));
            uint32_t head = a5 + 0x1D00u + queue * 4u;
            uint32_t entry = rd32(m, head) - 18u;
            wr16(m, entry + 16u, 0);
            wr16(m, entry + 14u, rd16(m, obj + 0xACu));
            wr16(m, entry + 12u, rd16(m, obj + 0x96u));
            wr16(m, entry + 10u, y);
            wr16(m, entry + 8u, x);
            wr32(m, entry + 4u, 0);
            wr32(m, entry, shape);
            wr32(m, head, entry);
            r->d[2] = head;
            r->a[2] = entry;
        }
        push_long(m, r, 0x00406Eu);
        update_box(m, r);
    }
    r->a[7] += 4u;
    r->a[6] = 0x003FBEu;
    wr32(m, obj, r->a[6]);
    r->a[7] += 4u;
    return 0;
}

/* 0x0049F2: classify the actor relative to the camera's active sector. */
static void sector_gate(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    uint16_t y = (uint16_t)(rd16(m, obj + 0x4Au) - rd16(m, a5 + 0x1BC6u));
    if (!inside_bounds(m, 0x004A36u, y)) {
        r->d[0] = set_word(r->d[0], 0xFFFFu);
    } else {
        int16_t x = (int16_t)(rd16(m, obj + 0x46u) + rd16(m, obj + 0x52u)
                            - rd16(m, a5 + 0x1BC4u));
        int16_t right = (int16_t)rd16(m, 0x004A3Cu);
        int16_t left = (int16_t)rd16(m, 0x004A3Au);
        r->d[0] = set_word(r->d[0], 1);
        if (x > right) {
            r->d[1] = set_word(r->d[1], (uint16_t)(x - right));
        } else if (x >= left) {
            r->d[1] = set_word(r->d[1], (uint16_t)(x - left));
            wr8(m, obj + 0x5Eu, rd8(m, obj + 0x5Eu) | 0x40u);
            r->d[0] = set_word(r->d[0], 0);
        } else {
            r->d[1] = set_word(r->d[1], (uint16_t)(left - x));
        }
    }
    r->a[7] += 4u;
}

/* 0x00468A */
static int ground_contact(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0004u);
    r->d[0] = set_word(r->d[0], rd16(m, obj + 0x46u));
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, obj + 0x4Au) + 1u));
    push_long(m, r, 0x00469Eu);
    int first = probe_solid(m, r);
    int direction = 0;
    if (first != 0) {
        if (first > 0)
            r->a[1] = r->a[0];
        uint32_t box = rd32(m, obj + 4u);
        r->a[0] = box;
        uint16_t left = rd16(m, box);
        int16_t width = (int16_t)(rd16(m, box + 2u) - left);
        if (width != 0) {
            r->d[0] = set_word(r->d[0], (uint16_t)(left + (width >> 1)));
            r->d[1] = set_word(r->d[1], rd16(m, box + 4u));
            push_long(m, r, 0x0046CCu);
            int second = probe_solid(m, r);
            if (second == 1 && first < 0) {
                r->a[1] = r->a[0];
                if ((int16_t)rd16(m, r->a[1] + 0x1Au) > 0)
                    direction = 1;
            } else if (second < 0 && first > 1
                       && (int16_t)rd16(m, r->a[1] + 0x1Au) < 0) {
                direction = -1;
            }
        }
    }
    if (direction != 0)
        wr16(m, obj + 0x62u, (uint16_t)direction);
    r->d[0] = set_word(r->d[0], (uint16_t)direction);
    r->a[7] = sp + 4u;
    return direction;
}

/* 0x15039A */
static int is_regular_surface(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int regular = 1;
    if (rd16(m, a5 + 0x3790u) == 0u) {
        r->a[0] = a5 + 0x4A68u;
        uint16_t y = (uint16_t)(r->d[0] - rd16(m, a5 + 0x1BC6u));
        uint16_t attr = rd16(m, r->a[0] + (int16_t)y * 2);
        regular = attr != 0xBBBBu && attr != 0x0B0Bu;
    }
    r->d[0] = regular ? UINT32_MAX : 0u;
    r->a[7] += 4u;
    return regular;
}

/* 0x00393C: the allocation can dispatch a per-type initializer. */
static int spawn_available(const f3mem_t *m, f3regs_t *r)
{
    if (rd32(m, r->a[5] - 0x60EEu) < 0x403090u)
        return -1;
    r->d[0] = 0;
    r->a[7] += 4u;
    return 0;
}

/* 0x004A50: award points to the player encoded in the hit flags. */
static int award_hit(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], obj = r->a[4], hit = r->a[0], sp = r->a[7];
    uint8_t flags = rd8(m, hit + 0x10u);
    push_movem(m, r, 0x0203u);
    if ((flags & 0x20u) == 0) {
        uint32_t player = flags & 8u ? a5 + 0x9Au : a5 - 0x842u;
        uint32_t table = rd16(m, obj + 0x5Eu) & 2u ? 0x004B22u : 0x004AD2u;
        uint16_t points = rd16(m, table + (int16_t)rd16(m, obj + 0x5Au) * 2);
        push_long(m, r, hit);
        r->d[0] = set_word(r->d[0], rd16(m, obj + 0x4Au));
        push_long(m, r, 0x004A98u);
        if (is_regular_surface(m, r))
            points <<= 1;
        r->a[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        if ((flags & 0x80u) == 0) {
            points <<= 1;
            wr16(m, a5 - 0x60C0u, points);
            wr16(m, a5 - 0x60C6u, rd16(m, obj + 0x46u));
            wr16(m, a5 - 0x60C4u, rd16(m, obj + 0x4Au));
            wr16(m, a5 - 0x60C2u, 0x93u);
            push_long(m, r, 0x004AC6u);
            if (spawn_available(m, r) < 0)
                return -1;
        }
        wr32(m, player + 0x62u, rd32(m, player + 0x62u) + (int16_t)points);
    }
    r->d[0] = rd32(m, sp - 12u);
    r->d[1] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;
    return 0;
}

static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t ret)
{
    push_word(m, r, id);
    push_long(m, r, ret);
    int rc = snd_2F3A(m, r);
    r->a[7] += 2u;
    return rc;
}

/* 0x004CB0, 0x004CFC */
static int play_hit_sound(const f3mem_t *m, f3regs_t *r, int fatal)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    push_movem(m, r, 0x0101u);
    uint32_t table;
    if (fatal) {
        table = (int16_t)rd16(m, a5 - 0x60D6u) < 2 ? 0x004D40u : 0x004D48u;
    } else {
        uint32_t hit = rd32(m, r->a[4] + 4u);
        uint8_t flags = rd8(m, hit + 0x11u);
        if ((flags & 1u) == 0) {
            r->a[7] = sp + 4u;
            return 0;
        }
        table = (flags & 2u) ? 0x004D58u : 0x004D50u;
        if (rd8(m, table + 0x10u) & 8u)
            table += 0x10u;
    }
    uint16_t index = (uint16_t)(rd16(m, a5 - 0x60B2u) + 1u);
    wr16(m, a5 - 0x60B2u, index);
    if ((int16_t)index >= 4) {
        index = 0;
        wr16(m, a5 - 0x60B2u, 0);
    }
    int rc = play_sound(m, r, rd16(m, table + (int16_t)index * 2), 0x004D36u);
    r->a[7] = sp + 4u;
    return rc;
}

/* 0x0043B2 */
static int spawn_hit_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    push_movem(m, r, 0x0100u);
    uint16_t flags = (uint16_t)r->d[2] >> 8;
    r->d[2] = set_word(r->d[2], flags);
    if ((flags & 0x10u) == 0) {
        wr16(m, a5 - 0x60C6u, (uint16_t)r->d[0]);
        wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);
        wr16(m, a5 - 0x60C2u, 0x40u);
        push_long(m, r, 0x0043D2u);
        if (spawn_available(m, r) < 0)
            return -1;
    }
    r->a[7] = sp + 4u;
    return 0;
}

/* 0x004E0C / 0x15045E */
static int spawn_fatal_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint16_t y = (uint16_t)(rd16(m, obj + 0x4Au) - 0x18u);
    uint16_t x = rd16(m, obj + 0x46u);
    r->d[0] = set_word(r->d[0], y);
    push_word(m, r, 8u);
    push_word(m, r, 5u);
    push_word(m, r, y);
    push_word(m, r, x);
    push_long(m, r, 0x004E28u);
    push_movem(m, r, 0x0106u);
    r->d[1] = set_word(r->d[1], 8u);
    push_long(m, r, 0x15046Eu);
    unsigned mask = is_regular_surface(m, r) ? 3u : 7u;
    r->d[1] = set_word(r->d[1], (uint16_t)mask);
    push_long(m, r, 0x150484u);
    Ea_001338(m, r);
    if (((uint16_t)r->d[0] & mask) == 0u) {
        r->a[0] = rd32(m, 0x1504D2u + 5u * 4u);
        push_long(m, r, 0x15049Cu);
        Ea_001338(m, r);
        int offset = (int)(r->d[0] & 7u) * 8 + (int8_t)rd8(m, a5 - 0x7F30u) * 2;
        wr16(m, a5 - 0x60C6u, x);
        wr16(m, a5 - 0x60C4u, y);
        wr16(m, a5 - 0x60C2u, rd16(m, r->a[0] + offset));
        push_long(m, r, 0x1504CAu);
        if (spawn_available(m, r) < 0)
            return -1;
    }
    r->a[0] = rd32(m, sp - 16u);
    r->d[1] = rd32(m, sp - 24u);
    r->d[2] = rd32(m, sp - 20u);
    r->a[7] = sp + 4u;
    return 0;
}

/* 0x004B6E: register the ground-contact award for the appropriate player(s). */
static int award_ground_contact(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], hit = rd32(m, r->a[4] + 4u);
    r->a[0] = hit;
    uint8_t flags = rd8(m, hit + 0x10u) & 0x7Fu;
    wr8(m, hit + 0x10u, flags);
    unsigned mode = rd16(m, a5 - 0x6106u) & 3u;
    r->d[0] = set_word(r->d[0], (uint16_t)mode);
    unsigned players = mode == 1 ? 1u : 2u;
    if (mode == 3) {
        players = 0;
        if (r->a[1] == rd32(m, a5 - 0x800u) && rd16(m, a5 - 0x7FCu))
            players |= 1u;
        if (r->a[1] == rd32(m, a5 + 0xDCu) && rd16(m, a5 + 0xE0u))
            players |= 2u;
        r->d[0] = r->a[1];
        r->d[1] = set_word(r->d[1], rd16(m, 0x004BC6u + players * 2u));
    }
    for (unsigned player = 0; player < 2; ++player) {
        if ((players & (1u << player)) == 0u)
            continue;
        flags = (flags & 0xF7u) | (uint8_t)(player << 3);
        wr8(m, hit + 0x10u, flags);
        push_long(m, r, player ? 0x004BFCu : 0x004BF0u);
        if (award_hit(m, r) < 0)
            return -1;
    }
    r->a[7] += 4u;
    return 0;
}

static void set_script(const f3mem_t *m, f3regs_t *r, uint32_t script)
{
    uint32_t obj = r->a[4];
    wr32(m, obj + 0x1Cu, script);
    r->a[0] = obj + 0x34u;
    wr32(m, obj + 0x20u, r->a[0]);
    wr16(m, obj + 0x44u, 0);
}

int Ea_0B0BE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    uint16_t cooldown = rd16(m, obj + 0xCCu);
    r->d[0] = set_word(r->d[0], cooldown);                /* 0x0B0BE0 */
    if (cooldown)
        wr16(m, obj + 0xCCu, (uint16_t)(cooldown - 1u));
    push_long(m, r, 0x0B0BEEu);
    sector_gate(m, r);
    int16_t sector = (int16_t)r->d[0];
    if (sector < 0 || (sector > 0 && (int16_t)r->d[1] >= 0x20)) {
        /* 0x0B0BFA: BFSET branches on the previous bit value. */
        uint16_t bits = rd16(m, obj + 0x5Eu);
        wr16(m, obj + 0x5Eu, bits | 0x10u);
        if ((bits & 0x10u) == 0u || (bits & 0x4000u) != 0u) {
            if (bits & 0x10u)
                wr16(m, obj + 0x5Eu, bits | 0x4010u);
            set_script(m, r, 0x0B14BCu);
            return queue_actor(m, r);
        }
        wr16(m, obj + 0x5Eu, bits | 0x4010u);
    }

    /* 0x0B0C22 */
    if ((int16_t)rd16(m, obj + 0x56u) < 0)
        return queue_actor(m, r);
    uint32_t hit = rd32(m, obj + 4u);
    r->a[0] = hit;
    uint16_t status = rd16(m, hit + 0x10u);
    if (status == 0u) {
        /* 0x0B0D2A */
        push_long(m, r, 0x0B0D2Eu);
        if (ground_contact(m, r)) {
            wr16(m, obj + 0xCCu, 1);
            push_long(m, r, 0x0B0D3Eu);
            if (award_ground_contact(m, r) < 0)
                return -1;
            set_script(m, r, 0x0B147Eu);
        }
        return queue_actor(m, r);
    }

    uint8_t flags = (uint8_t)(status >> 8);
    wr16(m, obj + 0x56u, (uint16_t)(rd16(m, obj + 0x56u) - 1u));
    if (flags & 0x10u)
        wr16(m, obj + 0x56u, 0);
    if (flags & 0x40u) {
        /* 0x0B0D56 */
        push_long(m, r, 0x0B0D5Au);
        if (award_hit(m, r) < 0 || play_sound(m, r, 0x40u, 0x0B0D64u) < 0)
            return -1;
        set_script(m, r, 0x0AB9F2u);
        return queue_actor(m, r);
    }

    /* 0x0B0C50–0x0B0C92 */
    r->d[0] = set_word(r->d[0], rd16(m, hit + 0x14u));
    r->d[1] = set_word(r->d[1], rd16(m, hit + 0x16u));
    r->d[2] = set_word(r->d[2], status);
    push_long(m, r, 0x0B0C60u);
    if (spawn_hit_effect(m, r) < 0)
        return -1;
    r->d[0] = (rd16(m, obj + 0x5Eu) & 0x0400u) ? 4u : (flags & 1u) ? 0u : 2u;
    r->d[1] = set_word(r->d[1], (flags >> 1) & 1u);
    uint16_t facing = rd16(m, obj + 0xACu) ^ (uint16_t)r->d[1];
    r->d[2] = set_word(r->d[2], facing);
    if (facing)
        ++r->d[0];
    push_long(m, r, 0x0B0C92u);
    if (play_hit_sound(m, r, 0) < 0)
        return -1;
    wr16(m, obj + 0x62u, (uint16_t)r->d[0]);

    uint32_t scripts;
    if (rd16(m, obj + 0x56u) == 0u) {
        /* 0x0B0C9E */
        push_movem(m, r, 1u);
        push_long(m, r, 0x0B0CA6u);
        if (spawn_fatal_effect(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        push_long(m, r, 0x0B0CAEu);
        if (award_hit(m, r) < 0)
            return -1;
        wr16(m, hit + 0x10u, 0);
        wr16(m, obj + 0x56u, 0xFFFFu);
        wr16(m, obj + 0x5Eu, rd16(m, obj + 0x5Eu) | 0x8000u);
        push_long(m, r, 0x0B0CC2u);
        if (play_hit_sound(m, r, 1) < 0)
            return -1;
        scripts = 0x0B0CDEu;
    } else {
        /* 0x0B0CF6 */
        wr16(m, hit + 0x10u, 0);
        if (play_sound(m, r, 0x56u, 0x0B0D04u) < 0)
            return -1;
        wr16(m, obj + 0x5Eu, rd16(m, obj + 0x5Eu) & 0xFBFFu);
        scripts = 0x0B0D80u;
    }
    r->d[0] = rd32(m, scripts + (int16_t)r->d[0] * 4);
    set_script(m, r, r->d[0]);
    return queue_actor(m, r);
}
