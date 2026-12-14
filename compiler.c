#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

char variables[100][50];
int var_count = 0;
int loop_counter = 0;

int use_math = 0;
int use_time = 0;

char c_headers[50][100];
int header_count = 0;

char c_files[50][100];
int c_file_count = 0;

int variable_exists(const char *name) {
    for (int i = 0; i < var_count; i++) {
        if (strcmp(variables[i], name) == 0) return 1;
    }
    return 0;
}

void register_variable(const char *name) {
    if (!variable_exists(name) && var_count < 100) {
        strcpy(variables[var_count++], name);
    }
}

void trim(char *str) {
    char *start = str;
    while (isspace((unsigned char)*start)) start++;
    memmove(str, start, strlen(start) + 1);
    
    char *end = str + strlen(str) - 1;
    while (end >= str && isspace((unsigned char)*end)) {
        *end = '\0';
        end--;
    }
}

int ends_with(const char *str, const char *ext) {
    size_t len_str = strlen(str);
    size_t len_ext = strlen(ext);
    if (len_str <= len_ext) return 0;
    return strcmp(str + len_str - len_ext, ext) == 0;
}

// Install bc.exe globally on Windows
void install_language() {
    printf("Installing the .bc language...\n");
    system("mkdir C:\\bc 2>nul");
    
    char current_path[MAX_PATH];
    GetModuleFileNameA(NULL, current_path, MAX_PATH);
    
    if (CopyFileA(current_path, "C:\\bc\\bc.exe", FALSE)) {
        system("powershell -Command \"[Environment]::SetEnvironmentVariable('Path', [Environment]::GetEnvironmentVariable('Path', 'User') + ';C:\\bc', 'User')\"");
        printf("Success! Installed to C:\\bc\\bc.exe\n");
        printf("Restart your terminal and run: bc run index.bc\n");
    } else {
        printf("Error: Could not copy bc.exe to C:\\bc. Do not run install from inside C:\\bc.\n");
    }
}

int process_file(const char *filename, FILE *target) {
    FILE *source = fopen(filename, "r");
    if (!source) {
        printf("Error: Cannot open '%s'.\n", filename);
        return 0;
    }

    char line[256];
    while (fgets(line, sizeof(line), source)) {
        trim(line);
        if (strlen(line) == 0 || strncmp(line, "//", 2) == 0) continue;

        // 0. IMPORT
        if (strncmp(line, "import", 6) == 0 && (line[6] == ' ' || line[6] == '"')) {
            char *start = strchr(line, '"');
            char *end = strrchr(line, '"');
            if (start && end && start != end) {
                *end = '\0';
                char *module = start + 1;

                if (strcmp(module, "math") == 0) use_math = 1;
                else if (strcmp(module, "time") == 0) use_time = 1;
                else if (ends_with(module, ".bc")) {
                    if (!process_file(module, target)) {
                        fclose(source);
                        return 0;
                    }
                } else if (ends_with(module, ".h")) {
                    strcpy(c_headers[header_count++], module);
                } else if (ends_with(module, ".c")) {
                    strcpy(c_files[c_file_count++], module);
                }
            }
        }
        // 1. PRINT
        else if (strncmp(line, "print(", 6) == 0) {
            char *content = line + 6;
            char *close = strrchr(content, ')');
            if (close) *close = '\0';
            trim(content);

            if (content[0] == '"') {
                content++;
                char *end = strrchr(content, '"');
                if (end) *end = '\0';
                fprintf(target, "    printf(\"%s\\n\");\n", content);
            } else {
                fprintf(target, "    printf(\"%%d\\n\", (int)(%s));\n", content);
            }
        }
        // 2. IF / ELSE STATEMENTS
        else if (strncmp(line, "if", 2) == 0 && (line[2] == '(' || line[2] == ' ')) {
            char *start = strchr(line, '(');
            char *end = strrchr(line, ')');
            if (start && end) {
                *end = '\0';
                fprintf(target, "    if (%s) {\n", start + 1);
            }
        }
        else if (strstr(line, "else") != NULL) {
            if (strstr(line, "}") != NULL) {
                fprintf(target, "    } else {\n");
            } else {
                fprintf(target, "    else {\n");
            }
        }
        // 3. WHILE LOOP
        else if (strncmp(line, "while", 5) == 0 && (line[5] == '(' || line[5] == ' ')) {
            char *start = strchr(line, '(');
            char *end = strrchr(line, ')');
            if (start && end) {
                *end = '\0';
                fprintf(target, "    while (%s) {\n", start + 1);
            }
        }
        // 4. REPEAT LOOP
        else if (strncmp(line, "repeat", 6) == 0 && (line[6] == '(' || line[6] == ' ')) {
            char *start = strchr(line, '(');
            char *end = strrchr(line, ')');
            if (start && end) {
                *end = '\0';
                loop_counter++;
                fprintf(target, "    for (int _i%d = 0; _i%d < (%s); _i%d++) {\n", 
                        loop_counter, loop_counter, start + 1, loop_counter);
            }
        }
        // 5. BRACES
        else if (strcmp(line, "{") == 0) {}
        else if (strcmp(line, "}") == 0) {
            fprintf(target, "    }\n");
        }
        // 6. VARIABLE ASSIGNMENT
        else if (strchr(line, '=') != NULL && strstr(line, "==") == NULL && strstr(line, "!=") == NULL && strstr(line, "<=") == NULL && strstr(line, ">=") == NULL) {
            char *eq_sign = strchr(line, '=');
            *eq_sign = '\0';

            char *name = line;
            char *value = eq_sign + 1;
            trim(name);
            trim(value);

            int is_new = !variable_exists(name);
            if (is_new) register_variable(name);

            if (strncmp(value, "input(\"", 7) == 0) {
                char *prompt = value + 7;
                char *end = strchr(prompt, '"');
                if (end) *end = '\0';

                if (is_new) fprintf(target, "    int %s;\n", name);
                fprintf(target, "    printf(\"%s\");\n", prompt);
                fprintf(target, "    scanf(\"%%d\", &%s);\n", name);
            } else {
                if (is_new) fprintf(target, "    int %s = %s;\n", name, value);
                else fprintf(target, "    %s = %s;\n", name, value);
            }
        }
        // 7. C FUNCTION CALL
        else if (strchr(line, '(') != NULL && strchr(line, ')') != NULL) {
            fprintf(target, "    %s;\n", line);
        }
    }

    fclose(source);
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage:\n");
        printf("  bc run <file.bc>    Compile and run immediately\n");
        printf("  bc build <file.bc>  Compile to an .exe file\n");
        printf("  bc install          Install bc globally on your system\n");
        return 1;
    }

    if (strcmp(argv[1], "install") == 0) {
        install_language();
        return 0;
    }

    int direct_run = 0;
    const char *source_file = NULL;

    if (strcmp(argv[1], "run") == 0 && argc >= 3) {
        direct_run = 1;
        source_file = argv[2];
    } else if (strcmp(argv[1], "build") == 0 && argc >= 3) {
        source_file = argv[2];
    } else {
        source_file = argv[1];
    }

    if (!ends_with(source_file, ".bc")) {
        printf("Error: '%s' is not a valid .bc file!\n", source_file);
        return 1;
    }

    FILE *body = fopen("temp_body.c", "w");
    if (!process_file(source_file, body)) {
        fclose(body);
        remove("temp_body.c");
        return 1;
    }
    fclose(body);

    FILE *target = fopen("temp.c", "w");
    fprintf(target, "#include <stdio.h>\n#include <stdlib.h>\n");
    if (use_math) fprintf(target, "#include <math.h>\n");
    if (use_time) fprintf(target, "#include <time.h>\n");

    for (int i = 0; i < header_count; i++) {
        fprintf(target, "#include \"%s\"\n", c_headers[i]);
    }
    
    fprintf(target, "\nint main() {\n");

    body = fopen("temp_body.c", "r");
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), body)) {
        fputs(buffer, target);
    }
    fclose(body);
    remove("temp_body.c");

    fprintf(target, "    return 0;\n}\n");
    fclose(target);

    char exe_name[256];
    if (direct_run) {
        strcpy(exe_name, "_temp_run.exe");
    } else {
        size_t base_len = strlen(source_file) - 3;
        strncpy(exe_name, source_file, base_len);
        exe_name[base_len] = '\0';
        strcat(exe_name, ".exe");
    }

    char extra_c_files[1024] = "";
    for (int i = 0; i < c_file_count; i++) {
        strcat(extra_c_files, " \"");
        strcat(extra_c_files, c_files[i]);
        strcat(extra_c_files, "\"");
    }

    char command[2048];
    snprintf(command, sizeof(command), "gcc temp.c%s -o \"%s\" %s", 
             extra_c_files, exe_name, use_math ? "-lm" : "");

    if (system(command) == 0) {
        remove("temp.c");
        if (direct_run) {
            system(exe_name);
            remove(exe_name);
        } else {
            printf("Successfully built: %s\n", exe_name);
        }
    } else {
        printf("Compilation failed.\n");
    }

    return 0;
}
