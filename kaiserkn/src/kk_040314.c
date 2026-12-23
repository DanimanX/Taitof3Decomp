/* ROM 0x040314: initialize character-select graphics, then wait for both selections. */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint32_t resume)
{
    push_word(m, r, 1u);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

static int start_select_task(const f3mem_t *m, f3regs_t *r, uint32_t task,
                             uint32_t ret, int from_back)
{
    push_long(m, r, task); /* move.l #task,-(a7) */
    push_word(m, r, 10u); /* move.w #$a,-(a7) */
    push_long(m, r, ret); /* jsr */
    int result = from_back ? Kk_000CDC(m, r) : Kk_000C56(m, r);
    r->a[7] += 6u; /* addq.l #6,a7 */
    return result;
}

/* ROM 0x040E46: queue an upload, yielding for a frame before retrying a full queue. */
static int queue_palette(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x040E4Au); /* 0x040E46 jsr $27fa */
    if (Kk_0027FA(m, r) != 0)
        return -1;
    if ((uint16_t)r->d[1] == 0xFFFFu) { /* 0x040E4A beq */
        /* 0x040E4C-0x040E50 (no capture reaches it yet, not counted) */
        yield_frame(m, r, 0x040E54u);
        return 1;
    }
    r->a[7] += 4u; /* 0x040E58 rts */
    return 0;
}

static void load_palette(const f3mem_t *m, f3regs_t *r,
                         uint32_t range, uint32_t colors, uint32_t ret)
{
    r->d[0] = range; /* move.l #range,d0 */
    r->a[0] = colors; /* lea colors,a0 */
    push_long(m, r, ret); /* jsr $40e46 */
}

int Kk_040314(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t ret, entry;
    uint8_t player_mode;
    int status;

    switch (r->pc) {
    case 0x04036Au:
    case 0x040378u:
    case 0x040386u:
    case 0x04039Eu:
    case 0x0403ACu:
    case 0x040E18u:
    case 0x040E28u:
    case 0x04045Cu: ret = r->pc; goto upload_done;
    case 0x0403B0u: goto L_0403B0;
    case 0x040314u: goto start;
    case 0x04033Au: goto first_uploads;
    case 0x04038Eu: goto second_uploads;
    case 0x040402u: goto check_selection;
    case 0x040E34u: goto resume_palette_loop;
    case 0x040E54u: goto retry_upload;
    default: return -1;
    }

start:
    wr16(m, a5 + 0x40E4u, 0x5002u); /* 0x040314 */
    wr16(m, a5 + 0x40E6u, 0x1006u); /* 0x04031A */
    wr16(m, a5 + 0x40E8u, 0x5004u); /* 0x040320 */
    wr16(m, a5 + 0x40EAu, 0x1008u); /* 0x040326 */
    wr16(m, a5 + 0x40E2u, 0x5EEEu); /* 0x04032C */
    return yield_frame(m, r, 0x04033Au); /* 0x040332-0x040336 */

first_uploads:
    r->a[7] += 2u; /* 0x04033A */
    if (start_select_task(m, r, 0x041664u, 0x04034Au, 0) != 0) /* 0x04033C-0x04034A */
        return -1;
    if (start_select_task(m, r, 0x0415E0u, 0x04035Au, 1) != 0) /* 0x04034C-0x04035A */
        return -1;
    load_palette(m, r, 0x1280001Fu, 0x03F0ACu, 0x04036Au); /* 0x04035C-0x040366 */
    goto run_upload;
second_initial_upload:
    load_palette(m, r, 0x1300001Fu, 0x03F16Cu, 0x040378u); /* 0x04036A-0x040374 */
    goto run_upload;
third_initial_upload:
    load_palette(m, r, 0x12A0001Fu, 0x03F0ECu, 0x040386u); /* 0x040378-0x040382 */
    goto run_upload;
initial_uploads_done:
    return yield_frame(m, r, 0x04038Eu); /* 0x040386-0x04038A */

second_uploads:
    r->a[7] += 2u; /* 0x04038E */
    load_palette(m, r, 0x12C0001Fu, 0x03EFECu, 0x04039Eu); /* 0x040390-0x04039A */
    goto run_upload;
fifth_initial_upload:
    load_palette(m, r, 0x1F60001Fu, 0x03F0ECu, 0x0403ACu); /* 0x04039E-0x0403A8 */
    goto run_upload;

    /* ROM 0x040DDE: queue two palette uploads per character, yielding after each pair. */
start_palette_loop:
    push_long(m, r, 0x0403B0u); /* 0x0403AC */
    r->d[0] = 0x1820001Fu; /* 0x040DDE */
    r->d[7] = 8u; /* 0x040DE4 */
    r->a[4] = 0x03F1ACu; /* 0x040DE6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, a5 + 0x45BCu); /* 0x040DEA */
    if (((rd8(m, a5 + 0x4558u) | rd8(m, a5 + 0x4559u)) & 0x80u) == 0)
        r->d[6] = 0u; /* 0x040DEE-0x040DFA */
palette_loop:
    entry = rd32(m, r->a[4]);
    r->a[0] = rd32(m, entry + 8u); /* 0x040DFC */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, entry); /* 0x040E02 */
    if ((r->d[6] >> (r->d[1] & 31u)) & 1u) /* 0x040E06-0x040E08 */
        r->a[0] = rd32(m, entry + 12u); /* 0x040E0A */
    push_long(m, r, r->a[0]); /* 0x040E10 movem.l d0/a0,-(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x040E18u); /* 0x040E14 */
    goto run_upload;
second_character_upload:
    r->d[0] = rd32(m, r->a[7]); /* 0x040E18 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->d[0] += 0x01200000u; /* 0x040E1C-0x040E22 */
    push_long(m, r, 0x040E28u); /* 0x040E24 */
    goto run_upload;
character_uploads_done:
    r->d[0] = rd32(m, r->a[7]); /* 0x040E28 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return yield_frame(m, r, 0x040E34u); /* 0x040E2C-0x040E30 */
resume_palette_loop:
    r->a[7] += 2u; /* 0x040E34 */
    r->d[0] += 0x00200000u; /* 0x040E36-0x040E3C */
    r->a[4] += 4u; /* 0x040E3E */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); /* 0x040E40 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto palette_loop;
    r->a[7] += 4u; /* 0x040E44 rts */

L_0403B0:
    if (start_select_task(m, r, 0x042018u, 0x0403BEu, 0) != 0) /* 0x0403B0-0x0403BE */
        return -1;
    if (start_select_task(m, r, 0x042066u, 0x0403CEu, 0) != 0) /* 0x0403C0-0x0403CE */
        return -1;
    player_mode = rd8(m, a5 + 0x4561u); /* 0x0403D0 */
    if ((player_mode & 0x80u) == 0) { /* 0x0403D4 */
        if (player_mode == 0u) { /* 0x0403D6 */
            if (start_select_task(m, r, 0x041D08u, 0x0403E6u, 0) != 0) /* 0x0403D8-0x0403E8 */
                return -1;
        } else {
            if (start_select_task(m, r, 0x041D22u, 0x0403F8u, 0) != 0) /* 0x0403EA-0x0403F8 */
                return -1;
        }
    }
wait_for_selection:
    return yield_frame(m, r, 0x040402u); /* 0x0403FA-0x0403FE */

check_selection:
    r->a[7] += 2u; /* 0x040402 */
    if (rd8(m, a5 + 0x455Au) == 0u || rd8(m, a5 + 0x455Bu) == 0u) /* 0x040404-0x04040E */
        goto wait_for_selection;
    wr8(m, a5 + 0x4561u, 0xFFu); /* 0x040410 */
    if (rd8(m, a5 + 0x4558u) & 0x80u) { /* 0x040414-0x040418 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x454Cu); /* 0x04041A */
        entry = rd32(m, 0x03F1ACu + (uint32_t)((int16_t)r->d[0] * 4));
        wr16(m, a5 + 0x45ACu, rd16(m, entry)); /* 0x04041E-0x040426 */
    } else if (rd8(m, a5 + 0x4559u) & 0x80u) { /* 0x040428-0x04042C */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x454Eu); /* 0x04042E */
        entry = rd32(m, 0x03F1ACu + (uint32_t)((int16_t)r->d[0] * 4));
        wr16(m, a5 + 0x45ACu, rd16(m, entry)); /* 0x040432 */
    }
    player_mode = rd8(m, a5 + 0x4558u) | rd8(m, a5 + 0x4559u); /* 0x04043A-0x04043E */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | player_mode;
    if ((player_mode & 0x80u) && rd16(m, a5 + 0x13A6u) == 0xCu) { /* 0x040442-0x04044A */
        load_palette(m, r, 0x1F20001Fu, 0x0A37C0u, 0x04045Cu); /* 0x04044C-0x040458 */
        goto run_upload;
    }
    goto set_characters;
special_palette_done:
    if (start_select_task(m, r, 0x041D22u, 0x04046Au, 0) != 0) /* 0x04045C-0x04046A */
        return -1;
set_characters:
    player_mode = rd8(m, a5 + 0x4558u) | rd8(m, a5 + 0x4559u); /* 0x04046C-0x040470 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | player_mode;
    if ((player_mode & 0x80u) == 0) /* 0x040474 */
        wr8(m, a5 + 0x13CEu, 0xFFu); /* 0x040476 */
    r->a[2] = a5 + 0x31CCu; /* 0x04047A */
    r->a[3] = a5 + 0x33CCu; /* 0x04047E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x454Cu); /* 0x040482 */
    entry = rd32(m, 0x03F1ACu + (uint32_t)((int16_t)r->d[0] * 4));
    wr8(m, r->a[2] + 0xE8u, rd8(m, entry + 1u)); /* 0x040486 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x454Eu); /* 0x040490 */
    entry = rd32(m, 0x03F1ACu + (uint32_t)((int16_t)r->d[0] * 4));
    wr8(m, r->a[3] + 0xE8u, rd8(m, entry + 1u)); /* 0x040494 */
    r->pc = 0x04049Eu; /* fall through into the next task body */
    return 0;

retry_upload:
    r->a[7] += 2u; /* 0x040E54-0x040E56 */
run_upload:
    ret = rd32(m, r->a[7]);
    status = queue_palette(m, r);
    if (status != 0)
        return status < 0 ? -1 : 0;
upload_done:
    switch (ret) {
    case 0x04036Au: goto second_initial_upload;
    case 0x040378u: goto third_initial_upload;
    case 0x040386u: goto initial_uploads_done;
    case 0x04039Eu: goto fifth_initial_upload;
    case 0x0403ACu: goto start_palette_loop;
    case 0x040E18u: goto second_character_upload;
    case 0x040E28u: goto character_uploads_done;
    case 0x04045Cu: goto special_palette_done;
    default: r->pc = ret; return 0; /* called from another place */
    }
}
