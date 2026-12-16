#include <stdio.h>
#include <stdlib.h>

const char *g_source_code = "#include <stdio.h>\n"
                            "#include <stdlib.h>\n"
                            "\n"
                            "const char *g_source_code = \"\";\n"
                            "\n"
                            "void print_source_code(void) {\n"
                            "    printf(\"%s\n\", g_source_code);\n"
                            "}\n"
                            "\n"
                            "char *read_file(const char *path) {\n"
                            "    FILE *f = fopen(path, \"r\");\n"
                            "\n"
                            "    if (!f) exit(1);\n"
                            "\n"
                            "    fseek(f, 0, SEEK_END);\n"
                            "    int size = ftell(f);\n"
                            "    fseek(f, 0, SEEK_SET);\n"
                            "\n"
                            "    char *buffer = malloc(size + 1);\n"
                            "\n"
                            "    if (!buffer) exit(1);\n"
                            "\n"
                            "    fread(buffer, sizeof(char), size, f);\n"
                            "\n"
                            "    buffer[size - 1] = '\\0';\n"
                            "\n"
                            "    return buffer;\n"
                            "}\n"
                            "\n"
                            "void parse_q_lang(char *source) {\n"
                            "    if (!source) return;\n"
                            "\n"
                            "    while (*source) {\n"
                            "        switch(*source) {\n"
                            "            case 'q':\n"
                            "                print_source_code();\n"
                            "                break;\n"
                            "            case '\\0':\n"
                            "                return;\n"
                            "            default:\n"
                            "                break;\n"
                            "        }\n"
                            "        ++source;\n"
                            "    }\n"
                            "}\n"
                            "\n"
                            "int main(int argc, char **argv) {\n"
                            "    if (argc < 2) {\n"
                            "        fprintf(stderr, \"Usage: %s [FILE...]\n\"\n"
                            "                        \"If one of FILE... is -, then standard input is read.\n\", argv[0]);\n"
                            "        exit(1);\n"
                            "    }\n"
                            "\n"
                            "    for (int i = 1; i < argc; ++i) {\n"
                            "        if (argv[i][0] == '-') {\n"
                            "            for (;;) {\n"
                            "                int c = getchar();\n"
                            "\n"
                            "                switch (c) {\n"
                            "                    case EOF:\n"
                            "                        return 0;\n"
                            "                    case 'q':\n"
                            "                        print_source_code();\n"
                            "                        break;\n"
                            "                    default:\n"
                            "                        continue;\n"
                            "                }\n"
                            "            }\n"
                            "        } else {\n"
                            "            parse_q_lang(read_file(argv[i]));\n"
                            "        }\n"
                            "    }\n"
                            "\n"
                            "    return 0;\n"
                            "}\n";

void print_source_code(void) {
    printf("%s\n", g_source_code);
}

char *read_file(const char *path) {
    FILE *f = fopen(path, "r");

    if (!f) exit(1);

    fseek(f, 0, SEEK_END);
    int size = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *buffer = malloc(size + 1);

    if (!buffer) exit(1);

    fread(buffer, sizeof(char), size, f);

    buffer[size - 1] = '\0';

    return buffer;
}

void parse_q_lang(char *source) {
    if (!source) return;

    while (*source) {
        switch(*source) {
            case 'q':
                print_source_code();
                break;
            case '\0':
                return;
            default:
                break;
        }
        ++source;
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s [FILE...]\n"
                        "If one of FILE... is -, then standard input is read.\n", argv[0]);
        exit(1);
    }

    for (int i = 1; i < argc; ++i) {
        if (argv[i][0] == '-') {
            for (;;) {
                int c = getchar();

                switch (c) {
                    case EOF:
                        return 0;
                    case 'q':
                        print_source_code();
                        break;
                    default:
                        continue;
                }
            }
        } else {
            parse_q_lang(read_file(argv[i]));
        }
    }

    return 0;
}
