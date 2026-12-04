/* ROM 0x0EE4A4: interpret a format string at A0 and emit bytes or text tiles at A2. */
#include "bb_auto.h"

static void move_byte(uint32_t *reg, uint8_t byte)
{
    *reg = (*reg & 0xFFFFFF00u) | byte;
}

static void emit_char(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[6] - 4u) == 2u) {
        uint16_t tile = (uint16_t)(rd8(m, r->a[5] - 0x789Eu) << 8) | (uint8_t)r->d[0];

        r->d[0] = set_word(r->d[0], tile);
        wr16(m, r->a[2], tile);
        r->a[2] += 2u;
    } else {
        wr8(m, r->a[2]++, (uint8_t)r->d[0]);
    }
}

/* ROM 0x0EE558: accumulate a decimal field digit in D1. */
static int h_0EE558(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[1] = (uint32_t)((int16_t)r->d[1] * 10); /* 0x0EE558 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[0])); /* 0x0EE55C */
    r->a[7] += 4u;                             /* 0x0EE55E */
    return 0;
}

/* ROM 0x0EE5DA: set the text tile attribute from twice D0.B. */
static int h_0EE5DA(const f3mem_t *m, f3regs_t *r)
{
    uint8_t attribute = (uint8_t)(r->d[0] << 1); /* 0x0EE5DA */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | attribute;
    wr8(m, r->a[5] - 0x789Eu, attribute);      /* 0x0EE5DC */
    r->a[7] += 4u;                            /* 0x0EE5E0 */
    return 0;
}

/* ROM 0x0EE7DA: write leading spaces to reach the requested field width. */
static int h_0EE7DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame = r->a[6];
    uint8_t width = rd8(m, frame - 2u);             /* 0x0EE7DA */
    uint8_t precision;
    uint16_t spaces;

    move_byte(&r->d[1], width);
    if (width == 0)                                /* 0x0EE7DE */
        goto done;
    r->d[1] = set_word(r->d[1], (int8_t)width);      /* 0x0EE7E0 */
    precision = rd8(m, frame - 3u);                 /* 0x0EE7E2 */
    move_byte(&r->d[2], precision);
    if (precision != 0)
        r->d[2] = set_word(r->d[2], (int8_t)precision); /* 0x0EE7EC */
    spaces = (uint16_t)((int8_t)width -
             (precision == 0 ? (uint16_t)r->d[7] : (uint16_t)r->d[2]) - 1u); /* 0x0EE7E8-0x0EE7F0 */
    r->d[1] = set_word(r->d[1], spaces);
    if (!(spaces & 0x8000u)) {                      /* 0x0EE7F2 */
        move_byte(&r->d[0], ' ');                   /* 0x0EE7F4 */
        do {
            emit_char(m, r);                       /* 0x0EE7F8-0x0EE80C */
        } while (spaces-- != 0);                   /* 0x0EE80E */
        r->d[1] = set_word(r->d[1], spaces);
    }
done:
    r->a[7] += 4u;                                 /* 0x0EE812 */
    return 0;
}

/* ROM 0x0EE5E2: unsigned decimal entry. */
/* ROM 0x0EE5F0: signed decimal entry, sharing the decimal conversion and output. */
static int decimal_field(const f3mem_t *m, f3regs_t *r, int signed_value)
{
    uint32_t frame = r->a[6];
    uint16_t value = (uint16_t)r->d[0];
    uint16_t count, zeros;

    r->a[3] = frame - 0x10u;                   /* 0x0EE5E2 or 0x0EE5F0 */
    if (signed_value)
        wr8(m, r->a[3], 0);                   /* 0x0EE5F4 */
    if (value == 0) {                          /* 0x0EE5E6-0x0EE5E8 or 0x0EE5F6-0x0EE5F8 */
        wr8(m, r->a[3]++, 0);                  /* 0x0EE6D6 */
        wr8(m, r->a[3]++, '0');                /* 0x0EE6D8 */
        r->d[7] = 1;                          /* 0x0EE6DC */
    } else {
        if (!signed_value) {
            wr8(m, r->a[3], 0);               /* 0x0EE5EC */
        } else if (value & 0x8000u) {          /* 0x0EE5FC */
            wr8(m, r->a[3], '-');             /* 0x0EE5FE */
            value = (uint16_t)-value;         /* 0x0EE602 */
        }
        r->a[3] = frame - 0xAu;                /* 0x0EE604 */
        r->d[2] = 4;                          /* 0x0EE608 */
        do {
            uint8_t digit = (uint8_t)('0' | (value % 10u));

            value /= 10u;                     /* 0x0EE60A-0x0EE610 */
            wr8(m, --r->a[3], digit);          /* 0x0EE614-0x0EE61A */
            r->d[0] = ((uint32_t)digit << 16) | value; /* 0x0EE61C */
            r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u)); /* 0x0EE61E */
        } while ((uint16_t)r->d[2] != 0xFFFFu);

        r->a[3] = frame - 0xFu;                /* 0x0EE622 */
        r->d[7] = 5;                          /* 0x0EE626 */
        r->d[2] = 4;                          /* 0x0EE628 */
        do {
            r->d[7]--;                       /* 0x0EE62A */
            if (rd8(m, r->a[3]++) != '0')     /* 0x0EE62C */
                break;
            r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u)); /* 0x0EE630 */
        } while ((uint16_t)r->d[2] != 0xFFFFu);

        r->a[3]--;                           /* 0x0EE634 */
        count = (uint16_t)r->d[7];             /* 0x0EE636 */
        push_long(m, r, r->a[0]);             /* 0x0EE638 */
        r->a[0] = frame - 0xFu;                /* 0x0EE63A */
        do {
            wr8(m, r->a[0]++, rd8(m, r->a[3]++)); /* 0x0EE63E */
        } while (count-- != 0);                /* 0x0EE640 */
        r->d[1] = set_word(r->d[1], count);
        r->a[0] = rd32(m, r->a[7]);            /* 0x0EE644 */
        r->a[7] += 4u;
        r->d[7]++;                           /* 0x0EE646 */
    }

    r->d[6] = set_word(r->d[6], rd8(m, frame - 0x10u) != 0); /* 0x0EE648-0x0EE650 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + (uint16_t)r->d[6])); /* 0x0EE652 */
    push_long(m, r, 0x0EE658u);               /* 0x0EE654 */
    h_0EE7DA(m, r);
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - (uint16_t)r->d[6])); /* 0x0EE658 */
    if (rd8(m, frame - 0x10u) != 0) {          /* 0x0EE65A-0x0EE65E */
        move_byte(&r->d[0], '-');             /* 0x0EE660 */
        emit_char(m, r);                      /* 0x0EE664-0x0EE678 */
    }

    zeros = (uint16_t)(int16_t)(int8_t)rd8(m, frame - 3u); /* 0x0EE67A-0x0EE67E */
    r->d[1] = set_word(r->d[1], zeros);
    if (zeros != 0) {                         /* 0x0EE680 */
        zeros = (uint16_t)(zeros - (uint16_t)r->d[7] - (uint16_t)r->d[6] - 1u); /* 0x0EE682-0x0EE688 */
        if (!(zeros & 0x8000u)) {             /* 0x0EE68A */
            move_byte(&r->d[0], '0');         /* 0x0EE68C */
            do {
                emit_char(m, r);              /* 0x0EE690-0x0EE6A4 */
            } while (zeros-- != 0);            /* 0x0EE6A6 */
        }
        r->d[1] = set_word(r->d[1], zeros);
    }

    r->a[3] = frame - 0xFu;                    /* 0x0EE6B2 */
    count = (uint16_t)(r->d[7] - 1u);          /* 0x0EE6B6 */
    do {
        move_byte(&r->d[0], rd8(m, r->a[3]++)); /* 0x0EE6B8 */
        emit_char(m, r);                      /* 0x0EE6BA-0x0EE6CE */
    } while (count-- != 0);                    /* 0x0EE6D0 */
    r->d[7] = set_word(r->d[7], count);
    r->a[7] += 4u;                            /* 0x0EE6D4 */
    return 0;
}

/* ROM 0x0EE71A: count bytes before NUL at A3, leaving A3 intact. */
static int h_0EE71A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t scan = r->a[3];

    push_long(m, r, scan);                    /* 0x0EE71A */
    r->d[0] = UINT32_MAX;                     /* 0x0EE71C */
    do {
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 1u)); /* 0x0EE71E */
    } while (rd8(m, scan++) != 0);             /* 0x0EE720-0x0EE722 */
    r->a[3] = rd32(m, r->a[7]);                /* 0x0EE724 */
    r->a[7] += 8u;                            /* 0x0EE724-0x0EE726 */
    return 0;
}

/* ROM 0x0EE6E2: format a string from A3 using the field width and precision. */
static int h_0EE6E2(const f3mem_t *m, f3regs_t *r)
{
    uint8_t precision;
    uint16_t count;

    push_long(m, r, 0x0EE6E6u);              /* 0x0EE6E2 */
    h_0EE71A(m, r);
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]); /* 0x0EE6E6 */
    push_long(m, r, 0x0EE6ECu);              /* 0x0EE6E8 */
    h_0EE7DA(m, r);
    precision = rd8(m, r->a[6] - 3u);         /* 0x0EE6EC */
    count = (uint16_t)((precision == 0 ? (uint16_t)r->d[7] : (int8_t)precision) - 1); /* 0x0EE6F0-0x0EE6F8 */
    if (!(count & 0x8000u)) {                /* 0x0EE6FA */
        do {
            move_byte(&r->d[0], rd8(m, r->a[3]++)); /* 0x0EE6FC */
            emit_char(m, r);                 /* 0x0EE6FE-0x0EE712 */
        } while (count-- != 0);               /* 0x0EE714 */
    }
    r->d[1] = set_word(r->d[1], count);
    r->a[7] += 4u;                            /* 0x0EE718 */
    return 0;
}

/* ROM 0x0EE776: emit hex digits, zero-padding or keeping the low digits at the requested precision. */
static int h_0EE776(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame = r->a[6];
    uint8_t precision = rd8(m, frame - 3u);         /* 0x0EE776 */
    uint16_t count = (uint16_t)r->d[7];

    move_byte(&r->d[1], precision);
    if (precision != 0) {                          /* 0x0EE77A */
        uint16_t zeros = (uint16_t)((int8_t)precision - count - 1u); /* 0x0EE77C-0x0EE780 */

        r->d[1] = set_word(r->d[1], zeros);
        if (zeros & 0x8000u) {                     /* 0x0EE782 */
            uint16_t offset = (uint16_t)(count - (int8_t)precision); /* 0x0EE7A4-0x0EE7AC */

            r->d[2] = set_word(r->d[2], offset);
            r->a[3] = frame - 0x10u + (uint32_t)(int32_t)(int16_t)offset; /* 0x0EE7AE */
            count = (uint16_t)(int8_t)precision;
            goto emit;
        }
        move_byte(&r->d[0], '0');                   /* 0x0EE784 */
        do {
            emit_char(m, r);                       /* 0x0EE788-0x0EE79C */
        } while (zeros-- != 0);                    /* 0x0EE79E */
    }
    r->a[3] = frame - 0x10u;                        /* 0x0EE7B4-0x0EE7B8 */
emit:
    count--;                                      /* 0x0EE7BA */
    do {
        move_byte(&r->d[0], rd8(m, r->a[3]++));      /* 0x0EE7BC */
        emit_char(m, r);                           /* 0x0EE7BE-0x0EE7D2 */
    } while (count-- != 0);                        /* 0x0EE7D4 */
    r->d[1] = set_word(r->d[1], count);
    r->a[7] += 4u;                                 /* 0x0EE7D8 */
    return 0;
}

/* ROM 0x0EE728: convert D0.L to uppercase hex and emit the formatted field. */
static int h_0EE728(const f3mem_t *m, f3regs_t *r)
{
    r->a[3] = r->a[6] - 0x10u;                     /* 0x0EE728 */
    if (r->d[0] == 0) {                            /* 0x0EE72C */
        wr8(m, r->a[3], '0');                      /* 0x0EE730 */
        r->d[7] = 1;                               /* 0x0EE734 */
    } else {
        r->d[7] = 0;                               /* 0x0EE738 */
        r->d[2] = 0x80000007u;                     /* 0x0EE73A-0x0EE73C */
        do {
            r->d[0] = (r->d[0] << 4) | (r->d[0] >> 28); /* 0x0EE740 */
            r->d[1] = set_word(r->d[1], r->d[0] & 15u); /* 0x0EE742-0x0EE744 */
            if ((uint16_t)r->d[1] != 0 || !(r->d[2] & 0x80000000u)) { /* 0x0EE748-0x0EE74C */
                r->d[2] &= 0x7FFFFFFFu;            /* 0x0EE74E */
                wr8(m, r->a[3]++, rd8(m, 0x0EE766u + (uint16_t)r->d[1])); /* 0x0EE752 */
                r->d[7]++;                        /* 0x0EE756 */
            }
            r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u)); /* 0x0EE758 */
        } while ((uint16_t)r->d[2] != 0xFFFFu);
    }
    push_long(m, r, 0x0EE760u);                    /* 0x0EE75C */
    h_0EE7DA(m, r);
    push_long(m, r, 0x0EE764u);                    /* 0x0EE760 */
    h_0EE776(m, r);
    r->a[7] += 4u;                                 /* 0x0EE764 */
    return 0;
}

int Bb_0EE4A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame = r->a[6];

    for (;;) {
        uint8_t ch = rd8(m, r->a[0]++);             /* 0x0EE4A4 */

        move_byte(&r->d[0], ch);
        if (ch == 0)                               /* 0x0EE4A6-0x0EE4C6 */
            break;
        if (ch != '%') {                           /* 0x0EE4A8-0x0EE4AC */
            emit_char(m, r);                       /* 0x0EE4AE-0x0EE4C4 */
            continue;
        }

        wr8(m, frame - 2u, 0);                     /* 0x0EE4C8 */
        wr8(m, frame - 3u, 0);                     /* 0x0EE4CC */
        wr8(m, frame - 1u, 0);                     /* 0x0EE4D0 */
        for (;;) {
            uint32_t field;

            ch = rd8(m, r->a[0]++);                /* 0x0EE4D4 */
            move_byte(&r->d[0], ch);
            if (ch == '.') {                      /* 0x0EE4DE, 0x0EE560-0x0EE564 */
                wr8(m, frame - 1u, 0xFFu);
                continue;
            }
            if (ch < '0' || ch > '9')              /* 0x0EE51A-0x0EE528 */
                break;
            r->d[0] = set_word(r->d[0], ch & 15u); /* 0x0EE52E */
            field = frame - 2u;                   /* 0x0EE532-0x0EE538 */
            if (rd8(m, frame - 1u) != 0)
                field = frame - 3u;               /* 0x0EE548 */
            r->d[1] = rd8(m, field);               /* 0x0EE52C, 0x0EE538/0x0EE548 */
            push_long(m, r, field == frame - 2u ? 0x0EE540u : 0x0EE550u); /* 0x0EE53C/0x0EE54C */
            h_0EE558(m, r);
            wr8(m, field, (uint8_t)r->d[1]);        /* 0x0EE540/0x0EE550 */
        }

        switch (ch) {                              /* 0x0EE4D6-0x0EE518 */
        case 'C':
            move_byte(&r->d[0], rd8(m, frame - 2u)); /* 0x0EE568 */
            if (rd8(m, frame - 1u) == 0) {          /* 0x0EE56C-0x0EE570 */
                r->d[0] = set_word(r->d[0], rd16(m, r->a[1])); /* 0x0EE572 */
                r->a[1] += 2u;
            }
            push_long(m, r, 0x0EE578u);            /* 0x0EE574 */
            h_0EE5DA(m, r);
            break;
        case 'u':
            r->d[0] = set_word(r->d[0], rd16(m, r->a[1])); /* 0x0EE57C */
            r->a[1] += 2u;
            push_long(m, r, 0x0EE582u);            /* 0x0EE57E */
            decimal_field(m, r, 0);
            break;
        case 'd':
        case 'i':
            r->d[0] = set_word(r->d[0], rd16(m, r->a[1])); /* 0x0EE586 */
            r->a[1] += 2u;
            push_long(m, r, 0x0EE58Cu);            /* 0x0EE588 */
            decimal_field(m, r, 1);
            break;
        case 'x':
            r->d[0] = rd32(m, r->a[1]);            /* 0x0EE590 */
            r->a[1] += 4u;
            push_long(m, r, 0x0EE596u);            /* 0x0EE592 */
            h_0EE728(m, r);
            break;
        case 's':
            r->a[3] = rd32(m, r->a[1]);            /* 0x0EE59A */
            r->a[1] += 4u;
            push_long(m, r, 0x0EE5A0u);            /* 0x0EE59C */
            h_0EE6E2(m, r);
            break;
        case 'c':
            r->d[0] = set_word(r->d[0], rd16(m, r->a[1])); /* 0x0EE5A4 */
            r->a[1] += 2u;
            emit_char(m, r);                       /* 0x0EE5A6-0x0EE5BC */
            break;
        case '%':
            emit_char(m, r);                       /* 0x0EE5C0-0x0EE5D6 */
            break;
        }
    }
    r->a[7] += 4u;                                 /* 0x0EE4C6 */
    return 0;
}
