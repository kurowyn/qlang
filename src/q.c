#include <stdio.h>
#include <stdlib.h>

const char *g_source_code = "#include <stdio.h>\n"
                            "\n"
                            "const char *g_source_code = \"\";\n"
                            "\n"
                            "void print_source_code(void) {\n"
                            "    printf(\"%s\", g_source_code);\n"
                            "}\n"
                            "\n"
                            "int main(void) {\n"
                            "    for (;;) {\n"
                            "        int c = getchar();\n"
                            "\n"
                            "        switch (c) {\n"
                            "            case EOF:\n"
                            "                return 0;\n"
                            "            case 'q':\n"
                            "                print_source_code();\n"
                            "                break;\n"
                            "            default:\n"
                            "                continue;\n"
                            "        }\n"
                            "    }\n"
                            "\n"
                            "    return 0;\n"
                            "}";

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


