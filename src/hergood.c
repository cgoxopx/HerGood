#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// UTF-8 → Unicode codepoint 解码
int utf8_getc(FILE *f) {
    int c = fgetc(f);
    if (c < 0x80 || c == EOF)
        return c;

    int c2, c3, c4;

    if ((c & 0xE0) == 0xC0) {             // 2 bytes
        c2 = fgetc(f);
        return ((c & 0x1F) << 6) | (c2 & 0x3F);
    } else if ((c & 0xF0) == 0xE0) {      // 3 bytes
        c2 = fgetc(f);
        c3 = fgetc(f);
        return ((c & 0x0F) << 12) |
               ((c2 & 0x3F) << 6) |
               (c3 & 0x3F);
    } else if ((c & 0xF8) == 0xF0) {      // 4 bytes
        c2 = fgetc(f);
        c3 = fgetc(f);
        c4 = fgetc(f);
        return ((c & 0x07) << 18) |
               ((c2 & 0x3F) << 12) |
               ((c3 & 0x3F) << 6) |
               (c4 & 0x3F);
    }
    return c;
}

// UTF-8 输入 → 读取完整 codepoint 的版本
int utf8_read_from_buffer(int *buf, int *pos, int size) {
    return buf[(*pos)++];
}

int main(int argc, char **argv) {
    if (argc < 2)
        return 1;

    // 读取 UTF-8 文件到 codepoint 数组
    int *prog = malloc(sizeof(int) * 65536);
    int plen = 0;

    FILE *f = fopen(argv[1], "r");
    if (!f) return 1;

    int ch;
    while ((ch = utf8_getc(f)) != EOF) {
        prog[plen++] = ch;
    }
    fclose(f);

    // Brainfuck 数据区
    int tape_size = 64;
    int *tape = calloc(tape_size, sizeof(int));
    int ptr = 0;

    // 扩容函数
    #define ENSURE_SIZE(idx) do { \
        if ((idx) < 0) { \
            fprintf(stderr, "宝宝你的指针移动到 <0 了\n"); \
            exit(1); \
        } \
        while ((idx) >= tape_size) { \
            int old = tape_size; \
            tape_size *= 2; \
            tape = realloc(tape, tape_size * sizeof(int)); \
            memset(tape + old, 0, (tape_size - old) * sizeof(int)); \
        } \
    } while(0)

    int ip = 0;

    while (ip < plen) {
        int c = prog[ip];

        // 指令映射（UTF-8 单字）
        if (c == L'好') { ptr++; ENSURE_SIZE(ptr); }
        else if (c == L'耶') { ptr--; ENSURE_SIZE(ptr); }
        else if (c == L'啊') tape[ptr]++;
        else if (c == L'坏') tape[ptr]--;
        else if (c == L'哦') /*putchar(tape[ptr]);*/printf("%c", tape[ptr]);
        else if (c == L'亲') tape[ptr] = getchar();

        // 循环处理 “，…。”
        else if (c == L'，' && tape[ptr] == 0) {
            int depth = 1;
            while (depth > 0) {
                ip++;
                if (ip >= plen) { fprintf(stderr, "宝宝你的循环有问题哦\n"); exit(1); }
                if (prog[ip] == L'，') depth++;
                else if (prog[ip] == L'。') depth--;
            }
        }
        else if (c == L'。' && tape[ptr] != 0) {
            int depth = 1;
            while (depth > 0) {
                ip--;
                if (ip < 0) { fprintf(stderr, "宝宝你的循环有问题哦\n"); exit(1); }
                if (prog[ip] == L'。') depth++;
                else if (prog[ip] == L'，') depth--;
            }
        }

        ip++;
    }

    free(tape);
    free(prog);
    return 0;
}
