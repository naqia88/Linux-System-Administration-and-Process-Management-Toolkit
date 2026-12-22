
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cstdlib>
#include <cstdio>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>
#include <filesystem>
#include <ctime>
#include <limits>
#include <cerrno>

using namespace std;
namespace fs = std::filesystem;

// Project folder
const fs::path PROJECT = fs::current_path();

// Read a number safely

int getNumber(string message) {
    string input;
    int number;

    while (true) {
        cout << message;
        getline(cin, input);

        stringstream ss(input);

        if (ss >> number) {
            ss >> ws;

            if (ss.peek() == EOF) {
                return number;
            }
        }

        cout << "Invalid input. Please enter a number.\n";
    }
}


// Check safe file names
bool validName(string name) {
    return !name.empty() &&
           name != "." && name != ".." &&
           name.find('/') == string::npos &&
           name.find('\\') == string::npos;
}

// Log every important operation
void writeLog(string message) {
    ofstream log("operations.log", ios::app);

    time_t now = time(nullptr);
    log << ctime(&now);
    log << "Operation: " << message << "\n";
    log << "-----------------------------\n";
}

// Run a Linux command and display its output
void runCommand(string command) {
    FILE* pipe = popen(command.c_str(), "r");

    if (!pipe) {
        cout << "Unable to execute command.\n";
        return;
    }

    char buffer[256];

    while (fgets(buffer, sizeof(buffer), pipe)) {
        cout << buffer;
    }

    pclose(pipe);
}

// MODULE 1: SYSTEM INFORMATION
void systemInformation() {
    cout << "\n------ SYSTEM INFORMATION ------\n";

    cout << "\nUsername:\n";
    runCommand("whoami");

    cout << "\nOperating System:\n";
    runCommand("uname -s");

    cout << "\nDate and Time:\n";
    runCommand("date");

    cout << "\nCPU Information:\n";
    runCommand("lscpu | grep -E 'Model name|CPU(s):'");

    cout << "\nMemory Usage:\n";
    runCommand("free -h");

    cout << "\nDisk Usage:\n";
    runCommand("df -h .");

    cout << "\nSystem Uptime:\n";
    runCommand("uptime -p");

    cout << "\nSystem information displayed successfully!\n";
    writeLog("System information displayed");
}

// MODULE 2: PROCESS MONITORING
void processMonitoring() {
    cout << "\n------ PROCESS MONITORING ------\n";
    cout << "1. Display Running Processes\n";
    cout << "2. Search for a Process\n";
    cout << "3. Terminate a Process\n";

    int choice = getNumber("Enter choice: ");

    if (choice == 1) {
        runCommand("ps -eo pid,ppid,stat,comm");
        writeLog("Running processes displayed");
    }

    else if (choice == 2) {
        string name;
        cout << "Enter process name: ";
        getline(cin, name);

        if (!validName(name)) {
            cout << "Invalid process name.\n";
            return;
        }

        string command = "pgrep -ax '" + name + "'";
        runCommand(command);
        writeLog("Process searched: " + name);
    }

    else if (choice == 3) {
        int pid = getNumber("Enter process ID: ");

        if (pid <= 1 || pid == getpid()) {
            cout << "This process ID cannot be terminated.\n";
            return;
        }

        if (kill(pid, SIGTERM) == 0) {
            cout << "Termination signal sent successfully!\n";
            writeLog("Termination requested for PID " + to_string(pid));
        }
        else {
            perror("Unable to terminate process");
        }
    }

    else {
        cout << "Invalid choice.\n";
    }
}

// MODULE 3: FILE AND DIRECTORY MANAGEMENT
void fileManagement() {
    cout << "\n------ FILE MANAGEMENT ------\n";
    cout << "1. Create File\n";
    cout << "2. Create Directory\n";
    cout << "3. Copy File\n";
    cout << "4. Rename File\n";
    cout << "5. Delete File\n";
    cout << "6. List Files\n";
    cout << "7. Display File Information\n";

    int choice = getNumber("Enter choice: ");

    string name, destination;

    if (choice == 1) {
        cout << "Enter file name: ";
        getline(cin, name);

        if (!validName(name)) {
            cout << "Invalid file name.\n";
            return;
        }

        if (fs::exists(PROJECT / name)) {
            cout << "File already exists.\n";
        }
        else {
            ofstream file(PROJECT / name);

            if (file) {
                cout << "File created successfully!\n";
                writeLog("File created: " + name);
            }
            else cout << "File creation failed.\n";
        }
    }

    else if (choice == 2) {
        cout << "Enter directory name: ";
        getline(cin, name);

        if (!validName(name)) {
            cout << "Invalid directory name.\n";
            return;
        }

        if (fs::create_directory(PROJECT / name))
            cout << "Directory created successfully!\n";
        else
            cout << "Directory already exists or creation failed.\n";

        writeLog("Directory creation requested: " + name);
    }

    else if (choice == 3) {
        cout << "Enter source file: ";
        getline(cin, name);

        cout << "Enter destination file: ";
        getline(cin, destination);

        if (!validName(name) || !validName(destination)) {
            cout << "Invalid file name.\n";
            return;
        }

        if (!fs::exists(PROJECT / name)) {
            cout << "Source file does not exist.\n";
        }
        else if (fs::exists(PROJECT / destination)) {
            cout << "Destination already exists.\n";
        }
        else {
            fs::copy_file(PROJECT / name, PROJECT / destination);
            cout << "File copied successfully!\n";
            writeLog("File copied: " + name);
        }
    }

    else if (choice == 4) {
        cout << "Enter old file name: ";
        getline(cin, name);

        cout << "Enter new file name: ";
        getline(cin, destination);

        if (!validName(name) || !validName(destination)) {
            cout << "Invalid file name.\n";
            return;
        }

        if (!fs::exists(PROJECT / name))
            cout << "File does not exist.\n";
        else if (fs::exists(PROJECT / destination))
            cout << "Destination already exists.\n";
        else {
            fs::rename(PROJECT / name, PROJECT / destination);
            cout << "File renamed successfully!\n";
            writeLog("File renamed: " + name);
        }
    }

    else if (choice == 5) {
        cout << "Enter file name to delete: ";
        getline(cin, name);

        if (!validName(name)) {
            cout << "Invalid file name.\n";
            return;
        }

        if (fs::remove(PROJECT / name)) {
            cout << "File deleted successfully!\n";
            writeLog("File deleted: " + name);
        }
        else cout << "File does not exist or cannot be deleted.\n";
    }

    else if (choice == 6) {
        cout << "\nProject Directory Contents:\n";

        for (const auto& item : fs::directory_iterator(PROJECT))
            cout << item.path().filename().string() << endl;
    }

    else if (choice == 7) {
        cout << "Enter file name: ";
        getline(cin, name);

        if (!validName(name) || !fs::exists(PROJECT / name)) {
            cout << "File does not exist.\n";
            return;
        }

        struct stat info;

        if (stat((PROJECT / name).c_str(), &info) == 0) {
            cout << "File size: " << info.st_size << " bytes\n";
            cout << "Owner ID: " << info.st_uid << endl;
            cout << "Permissions: " << oct << (info.st_mode & 0777)
                 << dec << endl;
        }

        writeLog("File information displayed: " + name);
    }

    else {
        cout << "Invalid choice.\n";
    }
}

// MODULE 4: PROCESS CREATION USING FORK
void processCreation() {
    cout << "\n------ PROCESS CREATION ------\n";
    cout << "Parent PID: " << getpid() << endl;

    pid_t children[2];

    for (int i = 0; i < 2; i++) {
        children[i] = fork();

        if (children[i] < 0) {
            perror("Fork failed");
            return;
        }

        if (children[i] == 0) {
            cout << "Child " << i + 1
                 << " PID: " << getpid() << endl;

            cout << "Child " << i + 1
                 << ": Task completed.\n";

            exit(0);
        }
    }

    for (int i = 0; i < 2; i++) {
        waitpid(children[i], nullptr, 0);
    }

    cout << "Parent: Both child processes completed.\n";
    writeLog("Two child processes created");
}

// MODULE 5: PROCESS EXECUTION USING EXECLP
void processExecution() {
    cout << "\n------ PROCESS EXECUTION ------\n";

    cout << "Before exec() call\n";
    cout << "Executing another program...\n";

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return;
    }

    if (pid == 0) {
        execlp("echo", "echo",
               "Hello from the executed program!", nullptr);

        // This line runs only if exec fails
        perror("exec failed");
        exit(1);
    }

    int status;
    waitpid(pid, &status, 0);

    if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
        cout << "Execution completed successfully!\n";

    cout << "Note: Statements after successful exec() do not execute "
         << "because the old program is replaced.\n";

    writeLog("Exec demonstration completed");
}

// MODULE 6: PROCESS TERMINATION AND SYNCHRONIZATION
void processSynchronization() {
    cout << "\n------ PROCESS SYNCHRONIZATION ------\n";

    // Demonstrate exit(0) and exit(1)
    for (int i = 0; i < 2; i++) {
        pid_t pid = fork();

        if (pid == 0) {
            if (i == 0) exit(0);
            else exit(1);
        }

        if (pid < 0) {
            perror("Fork failed");
            return;
        }

        int status;
        wait(&status);

        if (WIFEXITED(status))
            cout << "Child exit status: "
                 << WEXITSTATUS(status) << endl;
    }

    // Demonstrate waitpid()
    pid_t pid = fork();

    if (pid == 0) {
        cout << "Child: Performing task...\n";
        sleep(2);
        cout << "Child: Task completed.\n";
        exit(0);
    }

    if (pid < 0) {
        perror("Fork failed");
        return;
    }

    cout << "Parent: Waiting for child...\n";

    int status;
    waitpid(pid, &status, 0);

    if (WIFEXITED(status))
        cout << "Child Exit Status: "
             << WEXITSTATUS(status) << endl;

    // Demonstrate a zombie process
    cout << "\n--- ZOMBIE PROCESS DEMONSTRATION ---\n";

    pid = fork();

    if (pid == 0) exit(0);

    if (pid < 0) {
        perror("Fork failed");
        return;
    }

    sleep(1);

    cout << "Child has exited but parent has not collected it.\n";
    cout << "Checking child process state:\n";

    string command = "ps -o pid,ppid,stat,comm -p "
                     + to_string(pid);

    runCommand(command);

    waitpid(pid, nullptr, 0);
    cout << "Parent collected the child using waitpid().\n";

    // Demonstrate an orphan process
    cout << "\n--- ORPHAN PROCESS DEMONSTRATION ---\n";

    pid = fork();

    if (pid == 0) {
        pid_t grandchild = fork();

        if (grandchild == 0) {
            sleep(2);

            cout << "Orphan child PID: " << getpid() << endl;
            cout << "New Parent PID: " << getppid() << endl;

            exit(0);
        }

        if (grandchild > 0) exit(0);

        exit(1);
    }

    if (pid < 0) {
        perror("Fork failed");
        return;
    }

    waitpid(pid, nullptr, 0);
    cout << "Original child has exited. Waiting for orphan demo...\n";

    sleep(3);

    writeLog("Process synchronization demonstrated");
}

// MODULE 7: FILE PERMISSIONS
void filePermissions() {
    cout << "\n------ FILE PERMISSIONS ------\n";

    string name;
    cout << "Enter file name: ";
    getline(cin, name);

    if (!validName(name) || !fs::is_regular_file(PROJECT / name)) {
        cout << "File does not exist.\n";
        return;
    }

    struct stat info;

    if (stat((PROJECT / name).c_str(), &info) != 0) {
        perror("Unable to read permissions");
        return;
    }

    cout << "Current Permissions: "
         << oct << (info.st_mode & 0777) << dec << endl;

    cout << "\nAvailable permissions:\n";
    cout << "755 = Owner: rwx, Group: r-x, Others: r-x\n";
    cout << "644 = Owner: rw-, Group: r--, Others: r--\n";
    cout << "700 = Owner: rwx, Group: ---, Others: ---\n";

    string mode;
    cout << "Enter new permissions (755, 644 or 700): ";
    getline(cin, mode);

    if (mode != "755" && mode != "644" && mode != "700") {
        cout << "Invalid permission. Choose 755, 644 or 700.\n";
        return;
    }

    mode_t permission = (mode_t)strtol(mode.c_str(), nullptr, 8);

    if (chmod((PROJECT / name).c_str(), permission) == 0) {
        cout << "Permissions updated successfully!\n";
        cout << "New Permissions: " << mode << endl;
        writeLog("Permissions changed for " + name);
    }
    else {
        perror("Permission change failed");
    }
}

// ADVANCED FEATURE 1: SYSTEM HEALTH REPORT
void healthReport() {
    cout << "\n------ SYSTEM HEALTH REPORT ------\n";

    runCommand("lscpu | grep 'Model name'");
    runCommand("free -h");
    runCommand("df -h .");
    runCommand("uptime");

    ofstream report("health_report.txt");

    report << "SYSTEM HEALTH REPORT\n";
    time_t now = time(nullptr);
report << "Generated: " << ctime(&now);

    report.close();

    cout << "Health report file created: health_report.txt\n";
    writeLog("System health report generated");
}

// ADVANCED FEATURE 2: AUTOMATIC BACKUP
void automaticBackup() {
    string name;

    cout << "Enter file name to backup: ";
    getline(cin, name);

    if (!validName(name) || !fs::is_regular_file(PROJECT / name)) {
        cout << "File does not exist.\n";
        return;
    }

    fs::create_directories(PROJECT / "Backup");

    fs::copy_file(
        PROJECT / name,
        PROJECT / "Backup" / name,
        fs::copy_options::overwrite_existing
    );

    cout << "Backup created successfully!\n";
    writeLog("Backup created for " + name);
}

// ADVANCED FEATURE 3: EXECUTION LOG
void displayLog() {
    cout << "\n------ EXECUTION LOG ------\n";

    ifstream log("operations.log");

    if (!log) {
        cout << "No log file found yet.\n";
        return;
    }

    string line;

    while (getline(log, line))
        cout << line << endl;
}

// INTEGRATION CHALLENGE
void integrationChallenge() {
    cout << "\n------ INTEGRATION CHALLENGE ------\n";

    fs::path folder = PROJECT / "StudentRecords";
    fs::path student = folder / "student.txt";
    fs::path backup = PROJECT / "Backup";

    try {
        fs::create_directories(folder);

        cout << "StudentRecords directory created.\n";

        ofstream file(student);

        if (!file) {
            cout << "Unable to create student file.\n";
            return;
        }

        file << "Student File Processing System\n";
        file << "Operating Systems Project\n";
        file.close();

        cout << "student.txt created successfully.\n";

        if (chmod(student.c_str(), 0644) != 0) {
            perror("chmod failed");
            return;
        }

        cout << "File permission set to 644.\n";

        pid_t pid = fork();

        if (pid < 0) {
            perror("Fork failed");
            return;
        }

        if (pid == 0) {
            cout << "Child PID: " << getpid() << endl;
            cout << "Child executing another program...\n";

            execlp("echo", "echo",
                   "Student record processed successfully!",
                   nullptr);

            perror("exec failed");
            exit(1);
        }

        cout << "Parent waiting for child...\n";

        int status;
        waitpid(pid, &status, 0);

        if (WIFEXITED(status)) {
            cout << "Final process status: "
                 << WEXITSTATUS(status) << endl;
        }

        fs::create_directories(backup);

        fs::copy_file(
            student,
            backup / "student.txt",
            fs::copy_options::overwrite_existing
        );

        cout << "Student file backup created successfully!\n";
        cout << "INTEGRATION CHALLENGE COMPLETED!\n";

        writeLog("Integration challenge completed");
    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

// MAIN MENU
int main() {
    cout << "========================================\n";
    cout << " LINUX SYSTEM ADMINISTRATION TOOLKIT\n";
    cout << "========================================\n";

    while (true) {
        cout << "\n1. System Information\n";
        cout << "2. Process Monitoring\n";
        cout << "3. File and Directory Management\n";
        cout << "4. Process Creation (fork)\n";
        cout << "5. Process Execution (exec)\n";
        cout << "6. Process Termination and Synchronization\n";
        cout << "7. File Permissions Management\n";
        cout << "8. Advanced Features\n";
        cout << "9. Integration Challenge\n";
        cout << "10. Exit\n";

        int choice = getNumber("Enter your choice: ");

        switch (choice) {
            case 1:
                systemInformation();
                break;

            case 2:
                processMonitoring();
                break;

            case 3:
                fileManagement();
                break;

            case 4:
                processCreation();
                break;

            case 5:
                processExecution();
                break;

            case 6:
                processSynchronization();
                break;

            case 7:
                filePermissions();
                break;

            case 8: {
                cout << "\n------ ADVANCED FEATURES ------\n";
                cout << "1. System Health Report\n";
                cout << "2. Automatic Backup\n";
                cout << "3. Display Execution Log\n";

                int option = getNumber("Enter choice: ");

                if (option == 1) healthReport();
                else if (option == 2) automaticBackup();
                else if (option == 3) displayLog();
                else cout << "Invalid choice.\n";

                break;
            }

            case 9:
                integrationChallenge();
                break;

            case 10:
                cout << "Thank you for using the toolkit!\n";
                return 0;

            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}
