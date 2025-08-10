#include "../includes/cli.hpp"
#include "../includes/encyption.hpp"
#include<iostream>

using namespace std;

 
int main() {


 cli manager(".");
 

 int i;

 cout << "The options available are : \n"
      << "1.Generate Keys\n"
      << "2.List Keys\n"
	  << "3.Encrypt File\n"
	  << "4.Decrypt File\n";


 cin >> i;
 
 switch(i){
  
	case 1:{
		   cout << "enter the label" <<"\n"; 
		   string s;
		   cin >> s;
		   cin.ignore(numeric_limits<streamsize>::max(),'\n');
	       cout << "enter the type";
		   string type;
		   string bits;
                   cin >> type;
				   cout << "enter the number of bits \n";
				   cin >> bits;
                   manager.generate_key(s,type,bits);
		   break;
		}
	case 2: {
			cout << "The key available are :"<<"\n";
			manager.list_keys();
			break;
		}
	case 3:{
		   string str_filename,str2_password;
		   cout <<"Enter the file name\n";
		   cin >> str_filename;
		   cout <<"Enter the password\n";
		   cin >> str2_password;
		   Encrypt Encrypt(str2_password,str_filename);
		   Encrypt.encryptFile();
		   break;
	    }
		case 4:{
			string str_decryptfile,password;
			cout <<"Enter the file name\n";
			cin >> str_decryptfile;
			cout <<"Enter the password\n";
			cin >> password;
			Encrypt Encrypt(password,str_decryptfile);
			Encrypt.decryptFile();
			break;
		}
        default : {
			       cout<<"Enter an option" <<"\n";
	              break;
		}	  
  
 
       }  
  }
