#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAXLINE 1024
#define MAXARG 64

int main(void) {
    char line[MAXLINE];
    char *args[MAXARG];

    while (1) {
        printf("[Shell] ");
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\n");
            break;
        }

        /* 개행 문자 제거 */
        line[strcspn(line, "\r\n")] = '\0';

        /* strtok_r()을 이용한 명령줄 인수 분리 */
        int argc = 0;
        char *saveptr = NULL;
        char *token = strtok_r(line, " \t", &saveptr);
        while (token != NULL && argc < MAXARG - 1) {
            args[argc++] = token;
            token = strtok_r(NULL, " \t", &saveptr);
        }
        args[argc] = NULL;

        /* 빈 입력 처리 */
        if (argc == 0) {
            continue;
        }

        /* 종료 명령 처리 */
        if (strcmp(args[0], "exit") == 0) {
            break;
        }

        /* 후면 실행('&') 여부 확인 */
        int background = 0;
        if (strcmp(args[argc - 1], "&") == 0) {
            background = 1;
            args[argc - 1] = NULL;
            argc--;
            if (argc == 0) {
                continue;
            }
        }

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            continue;
        }

        if (pid == 0) {
            /* 자식 프로세스: execvp()로 명령 실행 */
            execvp(args[0], args);
            fprintf(stderr, "%s: 실행 불가\n", args[0]);
            exit(127);
        } else {
            /* 부모 프로세스 */
            if (!background) {
                int status;
                pid_t child = wait(&status);
                if (child < 0) {
                    perror("wait");
                }
            } else {
                printf("[%d] 백그라운드 프로세스 시작\n", pid);
            }
        }
    }

    return 0;
}
