#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAXLINE 1024
#define MAXARGS 64

static char *trim(char *s) {
    while (*s == ' ' || *s == '\t' || *s == '\n' || *s == '\r') s++;
    if (*s == '\0') return s;
    char *end = s + strlen(s) - 1;
    while (end > s && (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r')) {
        *end = '\0';
        end--;
    }
    return s;
}

static void run_single_cmd(char *cmd_str) {
    char *line = trim(cmd_str);
    if (*line == '\0') return;

    int background = 0;
    char *infile = NULL;
    char *outfile = NULL;

    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '&') {
        background = 1;
        line[len - 1] = '\0';
        line = trim(line);
        if (*line == '\0') return;
    }

    char *args[MAXARGS];
    int argc = 0;

    char *saveptr = NULL;
    char *token = strtok_r(line, " \t", &saveptr);
    while (token != NULL && argc < MAXARGS - 1) {
        if (strcmp(token, "<") == 0) {
            token = strtok_r(NULL, " \t", &saveptr);
            if (token == NULL) {
                fprintf(stderr, "syntax error: missing input file after '<'\n");
                return;
            }
            infile = token;
        } else if (strcmp(token, ">") == 0) {
            token = strtok_r(NULL, " \t", &saveptr);
            if (token == NULL) {
                fprintf(stderr, "syntax error: missing output file after '>'\n");
                return;
            }
            outfile = token;
        } else {
            args[argc++] = token;
        }
        token = strtok_r(NULL, " \t", &saveptr);
    }
    args[argc] = NULL;

    if (argc == 0) return;

    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return;
    }

    if (pid == 0) {
        if (infile != NULL) {
            int in_fd = open(infile, O_RDONLY);
            if (in_fd < 0) {
                perror(infile);
                _exit(1);
            }
            if (dup2(in_fd, STDIN_FILENO) < 0) {
                perror("dup2 stdin");
                close(in_fd);
                _exit(1);
            }
            close(in_fd);
        }

        if (outfile != NULL) {
            int out_fd = open(outfile, O_CREAT | O_TRUNC | O_WRONLY, 0660);
            if (out_fd < 0) {
                perror(outfile);
                _exit(1);
            }
            if (dup2(out_fd, STDOUT_FILENO) < 0) {
                perror("dup2 stdout");
                close(out_fd);
                _exit(1);
            }
            close(out_fd);
        }

        execvp(args[0], args);
        fprintf(stderr, "%s: command not found\n", args[0]);
        _exit(127);
    } else {
        if (background) {
            printf("[BG] pid=%d\n", pid);
        } else {
            int status;
            if (waitpid(pid, &status, 0) < 0) {
                perror("waitpid");
            }
        }
    }
}

int main(void) {
    char buf[MAXLINE];

    while (1) {
        printf("[shell] ");
        fflush(stdout);

        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            printf("\n");
            break;
        }

        char *save_semi = NULL;
        char *subcmd = strtok_r(buf, ";", &save_semi);
        while (subcmd != NULL) {
            run_single_cmd(subcmd);
            subcmd = strtok_r(NULL, ";", &save_semi);
        }
    }

    return 0;
}
