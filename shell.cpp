#include "shell.h"

bool handleBuiltIn(string input) {
    vector<string> args = split(input);
    if (args[0] == "exit") { cout << "Goodbye!\n"; exit(0); }
    if (args[0] == "cd") {
        if (args.size() < 2) cerr << "cd: missing argument\n";
        else if (chdir(args[1].c_str()) != 0) perror("cd");
        return true;
    }
    if (args[0] == "history") {
        for (int i = 0; i < history.size(); i++)
            cout << i + 1 << " " << history[i] << endl;
        return true;
    }
    if (args[0] == "jobs") {
        for (auto &job : backgroundJobs)
            cout << "[" << job.first << "] PID: " << job.second << endl;
        return true;
    }
    if (args[0] == "fg") {
        if (args.size() < 2) cerr << "fg: missing job id\n";
        else {
            int jid = stoi(args[1]);
            if (backgroundJobs.count(jid)) {
                waitpid(backgroundJobs[jid], NULL, 0);
                backgroundJobs.erase(jid);
            } else cerr << "fg: no such job\n";
        }
        return true;
    }
    if (args[0] == "bg") {
        if (args.size() < 2) cerr << "bg: missing job id\n";
        else {
            int jid = stoi(args[1]);
            if (backgroundJobs.count(jid)) kill(backgroundJobs[jid], SIGCONT);
            else cerr << "bg: no such job\n";
        }
        return true;
    }
    if (args[0] == "export") {
        if (args.size() == 2) putenv(&args[1][0]);
        else cerr << "export: usage export VAR=value\n";
        return true;
    }
    return false;
}

void startShell() {
    string input;
    while (true) {
        char cwd[1024];
        getcwd(cwd, sizeof(cwd));
        cout << "myshell:" << cwd << "$ ";
        getline(cin, input);
        if (input.empty()) continue;
        history.push_back(input);

        if (input[0] == '!' && input.size() > 1) {
            int id = stoi(input.substr(1));
            if (id > 0 && id <= history.size()) input = history[id - 1];
            else { cerr << "No such history id\n"; continue; }
        }
        if (handleBuiltIn(input)) continue;
        vector<string> pipelineParts = split(input, '|');
        if (pipelineParts.size() > 1) {
            vector<vector<string>> commands;
            for (auto &part : pipelineParts) commands.push_back(split(part));
            executePipeline(commands);
            continue;
        }
        vector<string> args = split(input), finalArgs;
        string infile = "", outfile = "";
        bool append = false, background = false;
        for (int i = 0; i < args.size(); i++) {
            if (args[i] == "<" && i + 1 < args.size()) infile = args[++i];
            else if (args[i] == ">" && i + 1 < args.size()) { outfile = args[++i]; append = false; }
            else if (args[i] == ">>" && i + 1 < args.size()) { outfile = args[++i]; append = true; }
            else if (args[i] == "&") background = true;
            else finalArgs.push_back(args[i]);
        }
        if (!finalArgs.empty()) executeCommand(finalArgs, background, infile, outfile, append);
    }
}