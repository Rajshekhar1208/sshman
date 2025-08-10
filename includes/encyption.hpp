#pragma once

#ifndef ENCRYPTION_HPP

#define ENCRYPTION_HPP

#include<iostream>
#include<openssl/evp.h>
#include<openssl/rand.h>
#include<openssl/err.h>
#include<openssl/sha.h>

#include<cstring>
#include<vector>
#include<fstream>
#include<cstdio>
#include<filesystem>
#include<stdlib.h>
#include<unistd.h>


constexpr int SALT_SIZE = 8;
constexpr int KEY_SIZE = 32;
constexpr int IV_SIZE = 16 ;



class Encrypt{
    public:
         Encrypt(const std::string& password,const std::string& inFile);
    
         bool encryptFile();
         

         bool decryptFile();

     private:
          bool deriveKey(const std::string& password , unsigned char* salt , unsigned char* key , unsigned char* iv);
          std::string password_;
          std::string inFile_;
};



#endif

