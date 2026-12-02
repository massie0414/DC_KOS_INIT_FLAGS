/*
 * KOS_INIT_FLAGS sample for Dreamcast (KallistiOS)
 *
 * KOS_INIT_FLAGS() は main() より前に KOS がどのサブシステムを初期化するか、
 * また実行ファイルにどのドライバをリンクするかを指定するマクロです。
 * 指定しなかった場合は KOS_INIT_FLAGS(INIT_DEFAULT) と同じ扱いになります。
 *
 *   INIT_DEFAULT = INIT_IRQ | INIT_FS_ALL | INIT_MAPLE_ALL | INIT_CDROM
 *
 * このサンプルでは必要なものだけを選んで初期化します。
 *   INIT_IRQ         : 割り込みを有効化（ほぼ必須）
 *   INIT_CONTROLLER  : コントローラ用 maple ドライバ
 *   INIT_VMU         : VMU（ビジュアルメモリ）用 maple ドライバ
 *   INIT_FS_RAMDISK  : /ram（RAM ディスク）ファイルシステム
 *   INIT_MALLOCSTATS : 終了直前に malloc_stats() を出力
 *
 * 指定していない INIT_CDROM / INIT_NET / INIT_KEYBOARD などのドライバは
 * リンクされないため、実行ファイルも小さくなります。
 */

#include <kos.h>
#include <stdio.h>
#include <string.h>

#define MY_INIT_FLAGS (INIT_IRQ | INIT_CONTROLLER | INIT_VMU | \
                       INIT_FS_RAMDISK | INIT_MALLOCSTATS)

KOS_INIT_FLAGS(MY_INIT_FLAGS);

/* bfont の色は描画先のピクセル形式（ここでは RGB565）で指定する */
#define RGB565(r, g, b) ((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3))

#define LINE_H 26   /* BIOS フォント 1 行分の高さ（24px + 余白） */
#define LEFT   20

static int line_y(int line) {
    return 16 + line * LINE_H;
}

/* フラグが有効かどうかを 1 行表示する */
static void show_flag(int line, const char *name, uint32_t flag) {
    int on = (MY_INIT_FLAGS & flag) == flag;
    bfont_set_foreground_color(on ? RGB565(0, 255, 0) : RGB565(128, 128, 128));
    bfont_draw_str_vram_fmt(LEFT, line_y(line), true,
                            "%-17s %s", name, on ? "ON" : "off");
}

/* INIT_FS_RAMDISK で使えるようになった /ram に書き込み、読み戻す */
static int ramdisk_test(char *out, size_t outlen) {
    const char *msg = "Hello /ram!";
    file_t f;

    f = fs_open("/ram/test.txt", O_WRONLY | O_CREAT | O_TRUNC);
    if(f == FILEHND_INVALID)
        return -1;
    fs_write(f, msg, strlen(msg));
    fs_close(f);

    f = fs_open("/ram/test.txt", O_RDONLY);
    if(f == FILEHND_INVALID)
        return -1;
    memset(out, 0, outlen);
    fs_read(f, out, outlen - 1);
    fs_close(f);
    return 0;
}

int main(int argc, char **argv) {
    char rambuf[32];
    int ram_ok;
    int frame = 0;

    (void)argc;
    (void)argv;

    vid_set_mode(DM_640x480, PM_RGB565);
    vid_clear(0, 0, 48);
    bfont_set_background_color(RGB565(0, 0, 48));

    bfont_set_foreground_color(RGB565(255, 255, 0));
    bfont_draw_str_vram_fmt(LEFT, line_y(0), true,
                            "KOS_INIT_FLAGS sample  (flags=0x%08lX)",
                            (unsigned long)MY_INIT_FLAGS);

    show_flag(1, "INIT_IRQ",         INIT_IRQ);
    show_flag(2, "INIT_CONTROLLER",  INIT_CONTROLLER);
    show_flag(3, "INIT_VMU",         INIT_VMU);
    show_flag(4, "INIT_FS_RAMDISK",  INIT_FS_RAMDISK);
    show_flag(5, "INIT_MALLOCSTATS", INIT_MALLOCSTATS);
    show_flag(6, "INIT_CDROM",       INIT_CDROM);
    show_flag(7, "INIT_NET",         INIT_NET);
    show_flag(8, "INIT_KEYBOARD",    INIT_KEYBOARD);

    ram_ok = ramdisk_test(rambuf, sizeof(rambuf));
    bfont_set_foreground_color(RGB565(255, 255, 255));
    bfont_draw_str_vram_fmt(LEFT, line_y(10), true, "/ram test: %s",
                            ram_ok == 0 ? rambuf : "FAILED");

    printf("KOS_INIT_FLAGS sample started. flags=0x%08lX\n",
           (unsigned long)MY_INIT_FLAGS);

    bfont_set_foreground_color(RGB565(0, 255, 255));
    bfont_draw_str_vram_fmt(LEFT, line_y(16), true,
                            "Press START to exit");

    for(;;) {
        maple_device_t *cont = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);
        maple_device_t *vmu  = maple_enum_type(0, MAPLE_FUNC_MEMCARD);
        uint32_t buttons = 0;

        if(cont) {
            cont_state_t *st = (cont_state_t *)maple_dev_status(cont);
            if(st)
                buttons = st->buttons;
        }

        bfont_set_foreground_color(RGB565(255, 255, 255));
        bfont_draw_str_vram_fmt(LEFT, line_y(11), true,
                                "Controller: %-12s",
                                cont ? "connected" : "not found");
        bfont_draw_str_vram_fmt(LEFT, line_y(12), true,
                                "VMU       : %-12s",
                                vmu ? "connected" : "not found");
        bfont_draw_str_vram_fmt(LEFT, line_y(13), true,
                                "Buttons   : 0x%08lX  %c%c%c%c",
                                (unsigned long)buttons,
                                (buttons & CONT_A) ? 'A' : '-',
                                (buttons & CONT_B) ? 'B' : '-',
                                (buttons & CONT_X) ? 'X' : '-',
                                (buttons & CONT_Y) ? 'Y' : '-');
        bfont_draw_str_vram_fmt(LEFT, line_y(14), true,
                                "Frame     : %d", frame++);

        if(buttons & CONT_START)
            break;

        vid_waitvbl();
    }

    printf("Bye.\n");
    /* return 後、INIT_MALLOCSTATS により malloc_stats() が出力される */
    return 0;
}
