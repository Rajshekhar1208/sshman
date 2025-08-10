#pragma once
#include<string>


#define TYPE "ed25519"
#define BITS "4096"


using namespace std;


class cli 
{

   public:
         cli(const string& key_directory);

	     bool generate_key(const string&  label, const string& type = TYPE,const string& bits = BITS);
		 bool key_delete(const string& label);
		 string key_fingerprint(const string& label);

	     void list_keys() const;

  private:
	 string key_dir;

	 string expandPath(const string& path) const;
	 bool key_exists(const string& label) const;

};





