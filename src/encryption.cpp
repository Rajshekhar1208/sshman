#include "../includes/encyption.hpp"


Encrypt::Encrypt(const std::string& password , const std::string& inFile)
                 :password_(password),inFile_(inFile) { }



bool Encrypt::deriveKey(const std::string& password , unsigned char* salt , 
    unsigned char* key ,unsigned char* iv ){

        const EVP_CIPHER* cipher = EVP_aes_256_cbc();
        const EVP_MD* dgst = EVP_sha256();
        
        if(!EVP_BytesToKey(cipher,dgst,salt,(unsigned char*)password.c_str(),
                   password.length(),10000,key,iv)){
                    std::cerr << "Key Derivation Failed \n"; 
                    return false;
                   }
        
       return true;          

}

bool Encrypt::encryptFile(){


    unsigned char key[KEY_SIZE],iv[IV_SIZE];    


    std::ifstream in(inFile_,std::ios::binary);

    if(!in){
         std::cerr << "Error opening file: " << inFile_
              << " (" << strerror(errno) << ")\n";
          return false;
    }

    int fd;
    
    std::string tempfile = "/tmp/mytempXXXXXX";

    char temp[tempfile.size() + 1];
   
    std::copy(tempfile.begin(),tempfile.end(),temp);
    temp[tempfile.size()] = '\0';
    fd = mkstemp(temp);

    if(fd < 0){
        return false;
    }

    tempfile = temp;

    close(fd); 

    std::ofstream out(tempfile,std::ios::binary);
    if( !in || !out){
        std::cerr << "error reading file";
        return false;
    }

    unsigned char salt[SALT_SIZE];

    RAND_bytes(salt,sizeof(salt));

    out.write("Salted__",8);

    out.write(reinterpret_cast<char*>(salt),sizeof(salt));

    

    if(!deriveKey(password_,salt,key,iv)){
        return false;
    }

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();

    EVP_EncryptInit_ex(ctx,EVP_aes_256_cbc(),nullptr,key,iv);

    std::vector<unsigned char> inbuf(1024),outbuf(1024+EVP_MAX_BLOCK_LENGTH);
    
    int inlen,outlen;

    while (in.read(reinterpret_cast<char*>(inbuf.data()),inbuf.size()) || in.gcount() > 0)
    {
        inlen = static_cast<int>(in.gcount());
        EVP_EncryptUpdate(ctx,outbuf.data(),&outlen,inbuf.data(),inlen);
        out.write((char*)outbuf.data(),outlen);
    }

    EVP_EncryptFinal_ex(ctx,outbuf.data(),&outlen);

    out.write((char*)outbuf.data(),outlen);

    EVP_CIPHER_CTX_free(ctx);

    in.close();
    out.close();

    std::filesystem::copy(tempfile,inFile_,std::filesystem::copy_options::overwrite_existing);

    std::filesystem::remove(tempfile);

    return true;
    
}

bool Encrypt::decryptFile(){

    std::ifstream in(inFile_,std::ios::binary);
    if(!in){
      return false;
    }
    char header[8];
    unsigned char salt[SALT_SIZE];


    in.read(header, 8);
    if (std::strncmp(header, "Salted__", 8) != 0) {
       std::cerr << "Invalid file format\n";
       return false;
    }

    in.read(reinterpret_cast<char*>(salt), SALT_SIZE);

    unsigned char key[KEY_SIZE],iv[IV_SIZE];
    
    if (!deriveKey(password_, salt, key, iv)) {
        std::cerr << "Key derivation failed\n";
        return false;
    }
    std::vector<unsigned char> ciphertext((std::istreambuf_iterator<char>(in)),std::istreambuf_iterator<char>());
    
    in.close();

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();

    if(!ctx){
        std::cout << strerror(errno) <<"\n";
        return false;
    }

    if(!(EVP_DecryptInit_ex(ctx,EVP_aes_256_cbc(),nullptr,key,iv))){
        EVP_CIPHER_CTX_free(ctx);
        std::cerr <<strerror(errno) <<"\n";
        return false;
    }

    std::vector<unsigned char> plaintext(ciphertext.size() + EVP_CIPHER_block_size(EVP_aes_256_cbc()));

    int len = 0 , plaintext_len = 0;

    if((EVP_DecryptUpdate(ctx,plaintext.data(),&len,ciphertext.data(),ciphertext.size())) != 1){
        EVP_CIPHER_CTX_free(ctx);
        std::cerr <<strerror(errno) <<"\n";
        return false;
    }

    plaintext_len = len;

    if(EVP_DecryptFinal_ex(ctx,plaintext.data() + len,&len) != 1){
        EVP_CIPHER_CTX_free(ctx);
        std::cerr <<strerror(errno) <<"\n";
        return false;
    }

    plaintext_len += len;

    EVP_CIPHER_CTX_free(ctx);

    plaintext.resize(plaintext_len);

     
    char temp[] = "/tmp/mytempXXXXXX";
 
    int fd;

    fd = mkstemp(temp);

    if(fd < 0)
    {
        std::cerr <<"Error in creating file"<< "\n";
        return false;
    }
     
    std::string tempfile = temp;

    close(fd);



    std::ofstream out(tempfile,std::ios::binary);
    if (!out.is_open()) {
       std::cerr << "Failed to open tempfile for writing!\n";
       return false;
     }

    out.write(reinterpret_cast<char*>(plaintext.data()),plaintext.size());

    out.close();

    std::filesystem::copy(tempfile,inFile_,std::filesystem::copy_options::overwrite_existing);

    std::filesystem::remove(tempfile);

    return true;
}




 