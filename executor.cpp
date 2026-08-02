#include "executor.h"

void executeCommand(vector<string> args, bool background, string infile, string outfile, bool append) {
    pid_t pid = fork();
    if (pid == 0) {
        if (!infile.empty()) {
            int fd = open(infile.c_str(), O_RDONLY);
            if (fd < 0) { perror("Input"); exit(1); }
            dup2(fd, STDIN_FILENO);
            close(fd);
        }
        if (!outfile.empty()) {
            int flags = O_WRONLY | O_CREAT | (append ? O_APPEND : O_TRUNC);
            int fd = open(outfile.c_str(), flags, 0644);
            if (fd < 0) { perror("Output"); exit(1); }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }
        vector<char*> c_args = toCArray(args);
        if (execvp(c_args[0], c_args.data()) == -1) {
            perror("myshell");
            exit(1);
        }
    } else if (pid > 0) {
        if (background) {
            cout << "[" << jobCounter << "] " << pid << " running in background\n";
            backgroundJobs[jobCounter++] = pid;
        } else waitpid(pid, NULL, 0);
    } else perror("fork");
}

void executePipeline(vector<vector<string>> commands) {
    int n = commands.size(), in_fd = 0;
    for (int i = 0; i < n; i++) {
        int pipefd[2];
        if (i < n - 1) pipe(pipefd);
        pid_t pid = fork();
        if (pid == 0) {
            dup2(in_fd, 0);
            if (i < n - 1) dup2(pipefd[1], 1);
            if (i < n - 1) close(pipefd[0]);
            vector<char*> c_args = toCArray(commands[i]);
            execvp(c_args[0], c_args.data());
            perror("myshell");
            exit(1);
        } else {
            waitpid(pid, NULL, 0);
            if (i < n - 1) {
                close(pipefd[1]);
                in_fd = pipefd[0];
            }
        }
    }
}