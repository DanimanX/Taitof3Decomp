/* ROM 0x006FB4: the printf-style formatter.  A2 = format string, A3 = output
 * cursor, A4 = argument list; returns D0 = bytes written.  The 96-entry word
 * table at 0x7006 maps (char-0x20) to one of the handlers below (flags,
 * width/precision, radix, string, decimal, BCD, fixed point, %n, literal).
 * This routine is byte-identical to dariusg 0x005C62, relocated by 0x1352. */
#include "ea_auto.h"

/* ROM 0x007372: %p built eight lowercase hex digits; set length 8 and the
 * optional "0x" prefix (A1) before rendering. */
static uint16_t s_7372(f3regs_t *r, uint16_t flags)
{
    r->d[1] = 0;
    if (flags & 0x40u) {
        r->d[1] = 2;
        r->a[1] = 0x0072F0u;               /* "0x" */
    }
    return 8;
}

enum {
    ZERO_PAD = 0x02, LEFT_ALIGN = 0x04, PRECISION = 0x08,
    PLUS_SIGN = 0x10, SPACE_SIGN = 0x20, ALTERNATE = 0x40,
    SHORT_ARG = 0x80, EXTRA_PRECISION = 0x8000
};

typedef struct {
    const f3mem_t *m;
    f3regs_t *r;
    uint32_t frame, sp, fmt, dst, args;
    uint16_t flags, width, precision;
} formatter_t;

static void f_push_long(formatter_t *f, uint32_t value)
{
    f->sp -= 4u;
    wr32(f->m, f->sp, value);
}

static uint32_t next_arg(formatter_t *f)
{
    uint32_t value = rd32(f->m, f->args);
    f->args += 4u;
    return value;
}

static void emit(formatter_t *f, uint8_t c)
{
    wr8(f->m, f->dst++, c);
}

/* 0x007670..0x007750: the signed SUBQ/BLT followed by the DBRA loop. */
static void pad(formatter_t *f, uint16_t count, uint8_t c)
{
    for (int i = (int16_t)count; i > 0; --i)
        emit(f, c);
}

static uint16_t copy(formatter_t *f, uint32_t *src, uint16_t count)
{
    if ((int16_t)count <= 0)
        return (uint16_t)(count - 1u);
    do {
        uint8_t c = rd8(f->m, *src);
        ++*src;
        emit(f, c);
    } while (--count);
    return UINT16_MAX;
}

/* 0x00763A: apply the second precision, then dispatch the padding layout. */
static void render(formatter_t *f, uint16_t length)
{
    f3regs_t *r = f->r;
    uint16_t prefix = (uint16_t)r->d[1];
    if (f->flags & EXTRA_PRECISION) {
        uint16_t limit = rd16(f->m, f->frame - 2u);
        if ((int16_t)length > (int16_t)limit) {
            r->a[0] += (uint32_t)(int32_t)(int16_t)(length - limit);
            length = limit;
        }
    }

    uint32_t table = 0x007658u; /* 0x007650 and 0x007654 share this base. */
    uint32_t handler = table + (uint32_t)(int32_t)(int16_t)
        rd16(f->m, table + (f->flags & 0x0Eu));
    uint16_t zeroes = 0;
    if ((handler == 0x007668u || handler == 0x0076F2u) &&
        (int16_t)f->precision > (int16_t)length) {
        zeroes = (uint16_t)(f->precision - length);
        f->precision = UINT16_MAX; /* 0x007690 / 0x00770E */
    }
    uint16_t spaces = (uint16_t)(f->width - length - zeroes - prefix);
    if (handler == 0x007668u || handler == 0x0076A2u)
        pad(f, spaces, ' ');

    prefix = copy(f, &r->a[1], prefix);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | prefix;
    pad(f, handler == 0x0076CAu ? spaces : zeroes, '0');
    copy(f, &r->a[0], length);

    if (handler == 0x0076F2u || handler == 0x00772Cu)
        pad(f, spaces, ' ');
}

/* 0x00719A..0x0073B2: power-of-two conversions build digits backwards. */
static uint16_t format_radix(formatter_t *f, uint32_t handler)
{
    f3regs_t *r = f->r;
    uint32_t value = next_arg(f);
    int fixed = handler == 0x007356u || handler == 0x007386u;
    if (!fixed && (f->flags & SHORT_ARG))
        value = (uint16_t)value;
    r->d[1] = 0;
    if (!value && !fixed && (f->flags & PRECISION) && !f->precision)
        return 0;

    unsigned shift = handler == 0x00719Au ? 1u : handler == 0x0071F0u ? 3u : 4u;
    uint32_t digits = (handler == 0x0072F2u || handler == 0x007386u)
        ? 0x007344u : 0x0072E0u;
    r->a[1] = fixed ? digits : value;
    r->a[0] = f->frame - 2u;
    uint32_t remaining = value;
    uint16_t length = 0;
    do {
        unsigned digit = remaining & ((1u << shift) - 1u);
        uint8_t c = shift == 4u ? rd8(f->m, digits + digit) : (uint8_t)('0' + digit);
        wr8(f->m, --r->a[0], c);
        remaining >>= shift;
        ++length;
    } while (fixed ? length < 8u : remaining != 0u);

    if (handler == 0x007356u)
        return s_7372(r, f->flags);

    if ((f->flags & ALTERNATE) && (fixed || value)) {
        if (shift == 4u) {
            r->a[1] = digits + 16u;
            r->d[1] = 2;
        } else {
            wr8(f->m, --r->a[0], '0');
            ++length;
        }
    }
    return length;
}

/* 0x007254: DBEQ stops at NUL or after testing precision + 1 bytes. */
static uint16_t format_string(formatter_t *f)
{
    f3regs_t *r = f->r;
    uint32_t value = next_arg(f);
    int limited = (f->flags & PRECISION) != 0;
    f->flags &= (uint16_t)~PRECISION;
    r->d[1] = 0;
    if (!value)
        return 0;

    r->a[0] = r->a[1] = value;
    while (rd8(f->m, r->a[1]++)) {
        if (limited && --f->precision == UINT16_MAX)
            break;
    }
    uint32_t size = r->a[1] - value;
    r->a[1] = size;
    return (uint16_t)(size - 1u);
}

/* 0x0073D2 / 0x0073FA and 0x007578 / 0x007594: decimal sign prefix. */
static void decimal_sign(formatter_t *f, int negative)
{
    f3regs_t *r = f->r;
    r->d[1] = 0;
    if (negative) {
        r->d[1] = 1;
        r->a[1] = 0x00745Eu;
    } else if (f->flags & PLUS_SIGN) {
        r->d[1] = 1;
        r->a[1] = 0x00745Fu;
    } else if (f->flags & SPACE_SIGN) {
        r->d[1] = 2;
        r->a[1] = 0x007460u; /* The second byte of this prefix is NUL. */
    }
}

/* 0x007414 / 0x007484 / 0x0075AE: the paired DIVU.Ws give quotient and
 * remainder of the full longword. The unsigned loop also exposes the first
 * DIVU result in A1. */
static void decimal_digits(formatter_t *f, uint32_t value, int is_unsigned)
{
    f3regs_t *r = f->r;
    while (is_unsigned ? value > 9u : (int32_t)value > 9) {
        if (is_unsigned) {
            uint32_t high = value >> 17;
            r->a[1] = ((high % 5u) << 16) | (high / 5u);
        }
        wr8(f->m, --r->a[0], (uint8_t)('0' + value % 10u));
        value /= 10u;
    }
    wr8(f->m, --r->a[0], (uint8_t)('0' + value));
}

static uint16_t format_decimal(formatter_t *f, int is_unsigned)
{
    f3regs_t *r = f->r;
    uint32_t value = next_arg(f);
    if (is_unsigned && (f->flags & SHORT_ARG))
        value = (uint16_t)value;
    if (!value && (f->flags & PRECISION) && !f->precision) {
        r->d[1] = 0;
        return 0;
    }

    int negative = !is_unsigned && (int32_t)value < 0;
    if (is_unsigned)
        r->d[1] = 0;
    else
        decimal_sign(f, negative);
    if (negative) {
        value = 0u - value;
        if (value == 0x80000000u) {
            r->a[0] = 0x007454u;
            return 10;
        }
    }

    uint32_t end = f->frame - 2u;
    r->a[0] = end;
    f_push_long(f, end);
    decimal_digits(f, value, is_unsigned);
    end = rd32(f->m, f->sp);
    f->sp += 4u;
    return (uint16_t)(end - r->a[0]);
}

/* 0x0074CC: packed BCD with leading-zero suppression and a digit limit. */
static uint16_t format_bcd(formatter_t *f)
{
    f3regs_t *r = f->r;
    uint32_t value = next_arg(f);
    r->d[1] = 0;
    if (!value)
        return 0;
    r->a[1] = value;
    uint16_t digits = 8;
    if (f->flags & EXTRA_PRECISION) {
        f->flags &= (uint16_t)~EXTRA_PRECISION;
        digits = rd16(f->m, f->frame - 2u);
        if (!digits)
            return 0;
    }

    uint16_t bytes = (uint16_t)(digits - 1u);
    uint8_t mask = bytes & 1u ? 0xFFu : 0x0Fu;
    bytes = (uint16_t)((int16_t)bytes >> 1);
    uint8_t digit;
    do {
        digit = rd8(f->m, r->a[1]++) & mask;
        if (digit)
            break;
        mask = 0xFFu;
    } while (--bytes != UINT16_MAX);

    if (!digit) {
        if ((f->flags & PRECISION) && !f->precision)
            return 0;
        r->a[0] = 0x007344u;
        return 1;
    }

    --r->a[1];
    uint32_t start = f->frame - 0x22u;
    uint32_t dst = start;
    do {
        if (digit & 0xF0u)
            wr8(f->m, dst++, (uint8_t)('0' + (rd8(f->m, r->a[1]) >> 4)));
        uint8_t low = rd8(f->m, r->a[1]++) & 0x0Fu;
        wr8(f->m, dst++, (uint8_t)('0' + low));
        digit = 0xF0u; /* 0x007542 loops directly to the high-digit write. */
    } while (--bytes != UINT16_MAX);
    r->a[0] = start;
    return (uint16_t)(dst - start);
}

/* 0x007550: fixed-point conversion with separate integer and fraction shifts. */
static uint16_t format_fixed(formatter_t *f)
{
    f3regs_t *r = f->r;
    uint32_t point = f->frame - 0x12u;
    r->a[0] = point;
    uint16_t shift = 15;
    if (!(f->flags & PRECISION)) {
        f->precision = 6;
    } else if (f->flags & EXTRA_PRECISION) {
        f->flags &= (uint16_t)~EXTRA_PRECISION;
        shift = rd16(f->m, f->frame - 2u);
        if ((int16_t)shift > 28)
            shift = 28;
    }
    f->flags &= (uint16_t)~PRECISION;

    uint32_t value = rd32(f->m, f->args);
    int negative = (int32_t)value < 0;
    decimal_sign(f, negative);
    if (negative)
        value = 0u - value;
    if (value == 0x80000000u && shift == 0) {
        for (unsigned i = 0; i < 10; ++i)
            wr8(f->m, --r->a[0], rd8(f->m, --r->a[1]));
        r->d[1] = UINT16_MAX; /* 0x00758E: DBRA leaves D1.w at 0xFFFF. */
    } else {
        unsigned count = shift & 63u;
        decimal_digits(f, count < 32u ? value >> count : 0, 0);
    }
    f_push_long(f, r->a[0]);

    wr8(f->m, point++, '.');
    unsigned count = (28u - rd16(f->m, f->frame - 2u)) & 63u;
    value = next_arg(f);
    if ((int32_t)value < 0)
        value = 0u - value;
    value = count < 32u ? value << count : 0;
    /* 0x00761A DBEQ decrements only while the masked remainder is nonzero. */
    while ((value &= 0x0FFFFFFFu) != 0u && --f->precision != UINT16_MAX) {
        value *= 10u;
        wr8(f->m, point++, (uint8_t)('0' + (value >> 28)));
    }
    if ((int16_t)--f->precision >= 0) {
        do {
            wr8(f->m, point++, '0');
        } while (--f->precision != UINT16_MAX);
    }
    r->a[0] = rd32(f->m, f->sp);
    f->sp += 4u;
    return (uint16_t)(point - r->a[0]);
}

/* 0x007154: accumulate decimal width or precision in a word. */
static int format_number(formatter_t *f, uint16_t first)
{
    uint16_t number = first;
    for (;;) {
        uint8_t c = rd8(f->m, f->fmt);
        if (!c)
            return 0;
        if (c < '0' || c > '9')
            break;
        f->r->d[1] = (f->r->d[1] & 0xFFFF0000u) | (uint16_t)(number * 2u);
        number = (uint16_t)(number * 10u + c - '0');
        ++f->fmt;
    }
    f->r->d[1] = f->flags & PRECISION;
    if (!(f->flags & PRECISION))
        f->width = number;
    else if (!(f->flags & EXTRA_PRECISION))
        f->precision = number;
    else
        wr16(f->m, f->frame - 2u, number);
    return 1;
}

/* 0x006FDC: consume format modifiers up to one conversion or literal. */
static int format_specifier(formatter_t *f)
{
    f3regs_t *r = f->r;
    f->flags = f->width = 0;
    for (;;) {
        uint8_t c = rd8(f->m, f->fmt++);
        if (!c)
            return 0;
        /* Both brief PC-index extensions have scale 1, based at 5C9E/5CA2. */
        uint32_t table = 0x007006u;
        uint32_t handler = 0x007634u;
        if ((int8_t)c >= 0x20)
            handler = table + (uint32_t)(int32_t)(int16_t)
                rd16(f->m, table + 2u * (c - 0x20u));

        uint16_t length;
        switch (handler) {
        case 0x0070C6: f->flags |= SPACE_SIGN; continue;
        case 0x0070CE: f->flags |= ALTERNATE; continue;
        case 0x007110: f->flags |= PLUS_SIGN; continue;
        case 0x007118: f->flags |= LEFT_ALIGN; continue;
        case 0x00713C: f->flags |= ZERO_PAD; continue;
        case 0x007144: f->flags |= SHORT_ARG; continue;
        case 0x00714C:
        case 0x007150: continue;
        case 0x0070D6: {
            int16_t value = (int16_t)next_arg(f);
            if (!(f->flags & PRECISION)) {
                f->width = (uint16_t)(value < 0 ? -(int32_t)value : value);
                if (value < 0)
                    f->flags ^= LEFT_ALIGN;
            } else if (!(f->flags & EXTRA_PRECISION)) {
                f->precision = (uint16_t)(value < 0 ? 0 : value);
            } else {
                wr16(f->m, f->frame - 2u, (uint16_t)(value < 0 ? 0 : value));
            }
            continue;
        }
        case 0x007120:
            if (!(f->flags & PRECISION))
                f->precision = 0;
            else if (!(f->flags & EXTRA_PRECISION)) {
                f->flags |= EXTRA_PRECISION;
                wr16(f->m, f->frame - 2u, 0);
            }
            f->flags |= PRECISION;
            continue;
        case 0x007154:
            if (!format_number(f, (uint16_t)(c - '0')))
                return 0;
            continue;
        case 0x00719A:
        case 0x0071F0:
        case 0x00728E:
        case 0x0072F2:
        case 0x007356:
        case 0x007386: length = format_radix(f, handler); break;
        case 0x007246:
            f->args += 4u;
            r->a[0] = f->args - 1u;
            r->d[1] = 0;
            length = 1;
            break;
        case 0x007254: length = format_string(f); break;
        case 0x0073B6: {
            uint32_t count = f->dst - rd32(f->m, f->frame + 8u);
            r->a[0] = next_arg(f);
            if (f->flags & SHORT_ARG)
                wr16(f->m, r->a[0], (uint16_t)count);
            else
                wr32(f->m, r->a[0], count);
            length = (uint16_t)count;
            break;
        }
        case 0x0073CE:
        case 0x007462: length = format_decimal(f, handler == 0x007462u); break;
        case 0x0074CC: length = format_bcd(f); break;
        case 0x007550: length = format_fixed(f); break;
        case 0x007634:
            emit(f, c);
            return 1;
        default:
            /* The ROM's 96 entries all point to the handlers above. */
            return 0;
        }
        render(f, length);
        return 1;
    }
}

/* 0x006FC8: resume the format loop, then return from the enclosing call. */
static int finish_format(formatter_t *f)
{
    const f3mem_t *m = f->m;
    f3regs_t *r = f->r;
    for (;;) {
        uint8_t c = rd8(m, f->fmt++);
        if (c == '%') {
            if (!format_specifier(f)) {
                wr8(m, f->dst, 0);
                break;
            }
        } else {
            emit(f, c);
            if (!c) {
                --f->dst;
                break;
            }
        }
    }

    r->d[0] = f->dst - rd32(m, f->frame + 8u);
    for (unsigned i = 2; i <= 5; ++i, f->sp += 4u)
        r->d[i] = rd32(m, f->sp);
    for (unsigned i = 2; i <= 4; ++i, f->sp += 4u)
        r->a[i] = rd32(m, f->sp);
    r->a[6] = rd32(m, f->frame);
    r->a[7] = f->frame + 8u; /* UNLK and RTS. */
    return 0;
}


int Ea_006FB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame = r->a[7] - 4u;         /* 0x006FB4 link.w a6,#$ffde */
    formatter_t f = { .m = m, .r = r, .frame = frame, .sp = frame - 0x22u,
                      .precision = (uint16_t)r->d[5] };

    wr32(m, frame, r->a[6]);               /* the link saves A6 at (A6) */
    for (int i = 4; i >= 2; --i)           /* movem.l d2-d5/a2-a4,-(a7) */
        f_push_long(&f, r->a[i]);
    for (int i = 5; i >= 2; --i)
        f_push_long(&f, r->d[i]);
    f.fmt = rd32(m, frame + 12u);          /* 0x006FBC movea.l $c(a6),a2 */
    f.dst = rd32(m, frame + 8u);           /* 0x006FC0 movea.l $8(a6),a3 */
    f.args = rd32(m, frame + 16u);         /* 0x006FC4 movea.l $10(a6),a4 */
    return finish_format(&f);
}
