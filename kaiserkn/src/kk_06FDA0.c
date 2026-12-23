/* ROM 0x06FDA0: direction and distance from rounded coordinate differences. */
#include "kk_auto.h"

/* Round both coordinates to the selected grid, then index 64 two-byte cells per row. */
static void grid(f3regs_t *r, uint16_t x, uint16_t y, unsigned shift)
{
    uint16_t bias = (uint16_t)((1u << shift) >> 1);
    x = (uint16_t)(x + bias) >> shift;
    y = (uint16_t)(y + bias) >> shift;
    r->d[3] = set_word(r->d[3], (uint16_t)(y << (shift ? 7 : 6)));
    r->d[2] = set_word(r->d[2], (uint16_t)((y * 64u + x) * 2u));
}

int Kk_06FDA0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t x, y, size, offset;
    uint32_t table;
    r->a[0] = 0x00070AC0u; /* 0x06FDA0 */
    y = (uint16_t)(r->d[3] - r->d[1]); /* 0x06FDA4 */
    if (y & 0x8000u) { /* 0x06FDA6 */
        y = (uint16_t)-y; /* 0x0700BA */
        x = (uint16_t)(r->d[2] - r->d[0]); /* 0x0700BC */
        if (x & 0x8000u) { /* 0x0700BE */
            x = (uint16_t)-x; /* 0x0700C2 */
            table = 0x000700E6u;
        } else table = 0x00070280u;
    } else {
        x = (uint16_t)(r->d[2] - r->d[0]); /* 0x06FDAA */
        if (x & 0x8000u) { /* 0x06FDAC */
            x = (uint16_t)-x; /* 0x06FF2C */
            table = 0x0006FF50u;
        } else table = 0x0006FDD0u;
    }
    size = x > y ? x : y; /* 0x06FDB0..0x06FDB8 0x06FF2E..0x06FF36 0x0700C4..0x0700CC 0x07025E..0x070266 */
    size += 32u; /* 0x06FDBA 0x06FF38..0x06FF38 0x0700CE..0x0700CE 0x070268..0x070268 */
    if (size >= 4096u) { /* 0x06FDBE..0x06FDC2 0x06FF3C..0x06FF40 0x0700D2..0x0700D6 0x07026C..0x070270 */
        r->d[2] = set_word(r->d[2], x);
        r->d[3] = set_word(r->d[3], y);
        r->d[0] = r->d[1] = 0xFFFFFFFFu; /* 0x06FD9A..0x06FD9C */
        r->a[7] += 4u; /* 0x06FD9E */
        return 0;
    }
    offset = rd16(m, table + 2u * (size >> 6)); /* 0x06FDC4..0x06FDC8 0x06FF44..0x06FF48 0x0700DA..0x0700DE 0x070274..0x070278 */
    r->d[0] = set_word(r->d[0], offset);
    switch (table + offset) { /* 0x06FDCC..0x06FDCC 0x06FF4C..0x06FF4C 0x0700E2..0x0700E2 0x07027C..0x07027C */
    case 0x0006FE50u:
        grid(r, x, y, 0); /* 0x06FE50..0x06FE54 */
        r->a[0] += (int16_t)r->d[2]; /* 0x06FE56 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u - rd8(m, r->a[0]++)); /* 0x06FE58..0x06FE5A */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 0; /* 0x06FE5C..0x06FE5E */
        r->a[7] += 4u; /* 0x06FE60 */
        return 0;
    case 0x0006FE62u:
        grid(r, x, y, 1); /* 0x06FE62..0x06FE70 */
        r->a[0] += (int16_t)r->d[2]; /* 0x06FE72 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u - rd8(m, r->a[0]++)); /* 0x06FE74..0x06FE76 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 1; /* 0x06FE78..0x06FE7C */
        r->a[7] += 4u; /* 0x06FE7E */
        return 0;
    case 0x0006FE80u:
        grid(r, x, y, 2); /* 0x06FE80..0x06FE90 */
        r->a[0] += (int16_t)r->d[2]; /* 0x06FE92 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u - rd8(m, r->a[0]++)); /* 0x06FE94..0x06FE96 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 2; /* 0x06FE98..0x06FE9E */
        r->a[7] += 4u; /* 0x06FEA0 */
        return 0;
    case 0x0006FEA2u:
        grid(r, x, y, 3); /* 0x06FEA2..0x06FEB2 */
        r->a[0] += (int16_t)r->d[2]; /* 0x06FEB4 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u - rd8(m, r->a[0]++)); /* 0x06FEB6..0x06FEB8 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 3; /* 0x06FEBA..0x06FEC2 */
        r->a[7] += 4u; /* 0x06FEC4 */
        return 0;
    case 0x0006FEC6u:
        grid(r, x, y, 4); /* 0x06FEC6..0x06FED6 */
        r->a[0] += (int16_t)r->d[2]; /* 0x06FED8 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u - rd8(m, r->a[0]++)); /* 0x06FEDA..0x06FEDC */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 4; /* 0x06FEDE..0x06FEE2 */
        r->a[7] += 4u; /* 0x06FEE4 */
        return 0;
    case 0x0006FEE6u:
        grid(r, x, y, 5); /* 0x06FEE6..0x06FEFA */
        r->a[0] += (int16_t)r->d[2]; /* 0x06FEFC */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u - rd8(m, r->a[0]++)); /* 0x06FEFE..0x06FF00 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 5; /* 0x06FF02..0x06FF06 */
        r->a[7] += 4u; /* 0x06FF08 */
        return 0;
    case 0x0006FF0Au:
        grid(r, x, y, 6); /* 0x06FF0A..0x06FF1C */
        r->a[0] += (int16_t)r->d[2]; /* 0x06FF1E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u - rd8(m, r->a[0]++)); /* 0x06FF20..0x06FF22 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 6; /* 0x06FF24..0x06FF28 */
        r->a[7] += 4u; /* 0x06FF2A */
        return 0;
    case 0x0006FFD0u:
        grid(r, x, y, 0); /* 0x06FFD0..0x06FFD4 */
        r->a[0] += (int16_t)r->d[2]; /* 0x06FFD6 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(128u + rd8(m, r->a[0]++)); /* 0x06FFD8..0x06FFDC */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 0; /* 0x06FFDE..0x06FFE0 */
        r->a[7] += 4u; /* 0x06FFE2 */
        return 0;
    case 0x0006FFE4u:
        grid(r, x, y, 1); /* 0x06FFE4..0x06FFF2 */
        r->a[0] += (int16_t)r->d[2]; /* 0x06FFF4 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(128u + rd8(m, r->a[0]++)); /* 0x06FFF6..0x06FFFA */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 1; /* 0x06FFFC..0x070000 */
        r->a[7] += 4u; /* 0x070002 */
        return 0;
    case 0x00070004u:
        grid(r, x, y, 2); /* 0x070004..0x070014 */
        r->a[0] += (int16_t)r->d[2]; /* 0x070016 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(128u + rd8(m, r->a[0]++)); /* 0x070018..0x07001C */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 2; /* 0x07001E..0x070024 */
        r->a[7] += 4u; /* 0x070026 */
        return 0;
    case 0x00070028u:
        grid(r, x, y, 3); /* 0x070028..0x070038 */
        r->a[0] += (int16_t)r->d[2]; /* 0x07003A */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(128u + rd8(m, r->a[0]++)); /* 0x07003C..0x070040 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 3; /* 0x070042..0x07004A */
        r->a[7] += 4u; /* 0x07004C */
        return 0;
    case 0x0007004Eu:
        grid(r, x, y, 4); /* 0x07004E..0x07005E */
        r->a[0] += (int16_t)r->d[2]; /* 0x070060 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(128u + rd8(m, r->a[0]++)); /* 0x070062..0x070066 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 4; /* 0x070068..0x07006C */
        r->a[7] += 4u; /* 0x07006E */
        return 0;
    case 0x00070070u:
        grid(r, x, y, 5); /* 0x070070..0x070084 */
        r->a[0] += (int16_t)r->d[2]; /* 0x070086 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(128u + rd8(m, r->a[0]++)); /* 0x070088..0x07008C */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 5; /* 0x07008E..0x070092 */
        r->a[7] += 4u; /* 0x070094 */
        return 0;
    case 0x00070096u:
        grid(r, x, y, 6); /* 0x070096..0x0700A8 */
        r->a[0] += (int16_t)r->d[2]; /* 0x0700AA */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(128u + rd8(m, r->a[0]++)); /* 0x0700AC..0x0700B0 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 6; /* 0x0700B2..0x0700B6 */
        r->a[7] += 4u; /* 0x0700B8 */
        return 0;
    case 0x00070166u:
        grid(r, x, y, 0); /* 0x070166..0x07016A */
        r->a[0] += (int16_t)r->d[2]; /* 0x07016C */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(128u - rd8(m, r->a[0]++)); /* 0x07016E..0x070174 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 0; /* 0x070176..0x070178 */
        r->a[7] += 4u; /* 0x07017A */
        return 0;
    case 0x0007017Cu:
        grid(r, x, y, 1); /* 0x07017C..0x07018A */
        r->a[0] += (int16_t)r->d[2]; /* 0x07018C */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(128u - rd8(m, r->a[0]++)); /* 0x07018E..0x070194 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 1; /* 0x070196..0x07019A */
        r->a[7] += 4u; /* 0x07019C */
        return 0;
    case 0x0007019Eu:
        grid(r, x, y, 2); /* 0x07019E..0x0701AE */
        r->a[0] += (int16_t)r->d[2]; /* 0x0701B0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(128u - rd8(m, r->a[0]++)); /* 0x0701B2..0x0701B8 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 2; /* 0x0701BA..0x0701C0 */
        r->a[7] += 4u; /* 0x0701C2 */
        return 0;
    case 0x000701C4u:
        grid(r, x, y, 3); /* 0x0701C4..0x0701D4 */
        r->a[0] += (int16_t)r->d[2]; /* 0x0701D6 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(128u - rd8(m, r->a[0]++)); /* 0x0701D8..0x0701DE */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 3; /* 0x0701E0..0x0701E8 */
        r->a[7] += 4u; /* 0x0701EA */
        return 0;
    case 0x000701ECu:
        grid(r, x, y, 4); /* 0x0701EC..0x0701FC */
        r->a[0] += (int16_t)r->d[2]; /* 0x0701FE */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(128u - rd8(m, r->a[0]++)); /* 0x070200..0x070206 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 4; /* 0x070208..0x07020C */
        r->a[7] += 4u; /* 0x07020E */
        return 0;
    case 0x00070210u:
        grid(r, x, y, 5); /* 0x070210..0x070224 */
        r->a[0] += (int16_t)r->d[2]; /* 0x070226 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(128u - rd8(m, r->a[0]++)); /* 0x070228..0x07022E */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 5; /* 0x070230..0x070234 */
        r->a[7] += 4u; /* 0x070236 */
        return 0;
    case 0x00070238u:
        grid(r, x, y, 6); /* 0x070238..0x07024A */
        r->a[0] += (int16_t)r->d[2]; /* 0x07024C */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(128u - rd8(m, r->a[0]++)); /* 0x07024E..0x070254 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 6; /* 0x070256..0x07025A */
        r->a[7] += 4u; /* 0x07025C */
        return 0;
    case 0x00070300u:
        grid(r, x, y, 0); /* 0x070300..0x070304 */
        r->a[0] += (int16_t)r->d[2]; /* 0x070306 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]++)); /* 0x070308..0x070308 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 0; /* 0x07030A..0x07030C */
        r->a[7] += 4u; /* 0x07030E */
        return 0;
    case 0x00070310u:
        grid(r, x, y, 1); /* 0x070310..0x07031E */
        r->a[0] += (int16_t)r->d[2]; /* 0x070320 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]++)); /* 0x070322..0x070322 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 1; /* 0x070324..0x070328 */
        r->a[7] += 4u; /* 0x07032A */
        return 0;
    case 0x0007032Cu:
        grid(r, x, y, 2); /* 0x07032C..0x07033C */
        r->a[0] += (int16_t)r->d[2]; /* 0x07033E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]++)); /* 0x070340..0x070340 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 2; /* 0x070342..0x070348 */
        r->a[7] += 4u; /* 0x07034A */
        return 0;
    case 0x0007034Cu:
        grid(r, x, y, 3); /* 0x07034C..0x07035C */
        r->a[0] += (int16_t)r->d[2]; /* 0x07035E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]++)); /* 0x070360..0x070360 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 3; /* 0x070362..0x07036A */
        r->a[7] += 4u; /* 0x07036C */
        return 0;
    case 0x0007036Eu:
        grid(r, x, y, 4); /* 0x07036E..0x07037E */
        r->a[0] += (int16_t)r->d[2]; /* 0x070380 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]++)); /* 0x070382..0x070382 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 4; /* 0x070384..0x070388 */
        r->a[7] += 4u; /* 0x07038A */
        return 0;
    case 0x0007038Cu:
        grid(r, x, y, 5); /* 0x07038C..0x0703A0 */
        r->a[0] += (int16_t)r->d[2]; /* 0x0703A2 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]++)); /* 0x0703A4..0x0703A4 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 5; /* 0x0703A6..0x0703AA */
        r->a[7] += 4u; /* 0x0703AC */
        return 0;
    case 0x000703AEu:
        grid(r, x, y, 6); /* 0x0703AE..0x0703C0 */
        r->a[0] += (int16_t)r->d[2]; /* 0x0703C2 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]++)); /* 0x0703C4..0x0703C4 */
        r->d[1] = (uint32_t)rd8(m, r->a[0]) << 6; /* 0x0703C6..0x0703CA */
        r->a[7] += 4u; /* 0x0703CC */
        return 0;
    default: return -1;
    }
}
