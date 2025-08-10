#include <iostream>
#include <filesystem>
#include <cstdlib>
#include <unistd.h>
#include <sys/wait.h>
#include "../includes/cli.hpp"
#include <string>
#include<cstdio>
#include<cstring>

using namespace std;
namespace fs = std::filesystem;

cli::cli(const string& key_directory)
    : key_dir(expandPath(fs::path(getenv("HOME"))/".ssh_manager"/"ssh_manager_key"/"keys")) {
   
  if(!fs::exists(key_dir)){
	  fs::create_directories(key_dir);
  } 
}

bool cli::generate_key(const string& label, const string& type,const string& bits) {
    string key_path = key_dir + '/' + label;

    if (key_exists(label)) {
        cerr << "This key already exists: " << key_path << "\n";
        return false;
    }

    cout << key_path << "\n";

    int pid = fork();
    if (pid == 0) {
        
        execlp("ssh-keygen", "ssh-keygen", "-t", type.c_str(),"-b",bits.c_str() ,"-f", key_path.c_str(), "-N", "", (char *)nullptr);
        perror("could not create key");
        exit(1);    
    } else if (pid > 0) {
        int status;
        waitpid(pid, &status, 0);

        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            cout << "ssh-keygen successful\n";
            return true;
        } else {
            cout << "ssh-keygen not successful\n";
            return false;
        }
    } else {
        perror("fork failed");
        return false;
    }
}

void cli::list_keys() const {
  
    
    for (const auto &entry : fs::directory_iterator(key_dir)) {
        if (entry.path().extension() == ".pub")
            cout << entry.path().filename() << "\n";
    }
}

bool cli::key_exists(const string& label) const {
    for (const auto &entry : fs::directory_iterator(key_dir)) {
        if (entry.path().filename() == label)
            return true;
    }
    return false;
}

string cli::expandPath(const string& path) const {
    if (!path.empty()) {
        if (path[0] == '~') {
            const char* file_path_hdir = getenv("HOME");
            if (file_path_hdir)
                return string(file_path_hdir) + path.substr(1);
            else {
                cout << "Could not resolve home directory path\n";
                return path;
            }
        } else {
            return path;
        }
    }
    cerr << "Path is empty\n";
    return path;
}


bool cli::key_delete(const string& label) {

  int file;


  if(!(fs::exists(fs::path(label)))){
         std::cerr << "Error file doesnt exist\n";
    }    


    if(!(fs::is_directory(fs::path(label)))){
         file = remove(label.c_str());
    }
    else{
        std::cerr <<"The label is a directory\n";
    }

    if(file != 0){
        std::cerr <<"Error in removing file" << strerror(errno) <<"\n";
        return false; 
    }

    return true;
}

string cli::key_fingerprint(const string&  path) {
    return "";
}
