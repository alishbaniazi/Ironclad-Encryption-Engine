#include <iostream>
using namespace std;
#include <fstream>

//function for finding power
int power(int n,int i){
    if(i==0) return 1 ;
    else{
        return n*power(n,i-1);
    }
}




int len(char* x){
    if (*x=='\0')       return 0;
    else 
        return 1+len(x+1);
}

char* get_pass(){
    char* pass=new char[1000];
    cout<<"Enter password::: ";
    cin>>pass;
    int x=len(pass);

    if(x==8)    
        return pass;
    else{
        cout<<"Invalid password!"<<endl;
        get_pass();
    }
}


//generating key
void gen_key(char pass[],int &result,int i){
    
    int bit =((1&(*(pass+8-i))));
    if (bit){ 
        result+=power(2,8-i);
    }
    if(i>=8)     return;
    else gen_key(pass,result,i+1);
}




int index(int length){

    int num_units = length/ 4;
    int middle_unit = num_units / 2;
    int middle_index = middle_unit * 4;  // Start of the middle unit

    return middle_index;
}


void gen_key_mod(char pass[],int &result,int i){
    
    int bit =(((2)&(*(pass+8-i))));
    bit=bit>>1;
    if (bit){ 
        result+=power(2,8-i);
    }
    if(i>=8)     return;
    else gen_key_mod(pass,result,i+1);
}

void getchar(char* arr, int& indx, int& key, int& keymod){
    // Decrypt character at current position
    char ch = *(arr + indx + 3);
    ch = ch ^ key;
    cout << ch;
    
    // Save next values into temporary variables FIRST

    int next_indx =(unsigned char) *(arr + indx);      // Read from current position
       //cout<<"Index before: "<<next_indx<<endl;

   
    next_indx*=4;
   // cout<<"Index after: "<<next_indx<<endl;
   // cout<<"NEXT INDEX: "<<next_indx<<endl;
    int next_keymod = *(arr + indx + 1); // Read from current position
    
    // Update key with current keymod
    key = key ^ keymod;
    
    // NOW update indx and keymod
    indx = next_indx;
    keymod = next_keymod;
    
}
void decrypt(char* arr,int&key,int&keymod,int&indx){
    if(indx/4==255){
        return;
    }
    else{
        getchar(arr,indx,key,keymod);    
        decrypt(arr,key,keymod,indx);
        
    }
}

int main(){
    
    //loading files
    cout<<"...LOADING FILES..."<<endl<<endl;
      std::ifstream fast("FAST.txt", std::ios::binary);
    if(fast.is_open())         cout<<"Reading Fast.txt...."<<endl;

    std::ifstream oop("OOP.txt", std::ios::binary);
    if(oop.is_open())         cout<<"Reading OOP.txt...."<<endl;

    std::ifstream sixseven("67.txt", std::ios::binary);
    if(sixseven.is_open())         cout<<"Reading 67.txt...."<<endl;

    std::ifstream end("end.txt", std::ios::binary);
    if(end.is_open())         cout<<"Reading end.txt...."<<endl;



    char* pass=get_pass();
    int key=0;
    gen_key(pass,key,1);                   //the generated key has been stored in result



    int key_mod=0;
    gen_key_mod(pass,key_mod,1);

    cout<<"[IDENTITY VERIFIED] KEY: "<<key<<endl<<endl;


    //finding length of files
    int l_fast=0,l_oop=0,l_67=0,l_end=0;
    
    char*fast_c=new char[1000];
    fast.read(fast_c,1000);
    l_fast=fast.gcount();

    char*oop_c= new char[1000];
    oop.read(oop_c,1000);
    l_oop=oop.gcount();

    char*end_c=new char[1000];
    end.read(end_c,1000);
    l_end=end.gcount();

    char*sixseven_c= new char[1000];
    sixseven.read(sixseven_c,1000);
    l_67=sixseven.gcount();

    
    fast.close();
    oop.close();
    end.close();
    sixseven.close();

    
    int middle_index =index(l_fast);  // Start of the middle unit    
    cout<<"Reading FAST.txt...\n[CONTENT]: ";
    decrypt(fast_c,key,key_mod,middle_index);

    key=0;
    gen_key(pass,key,1);
    key_mod=0;
    gen_key_mod(pass,key_mod,1);
    
    middle_index =index(l_oop);  // Start of the middle unit    
    cout<<endl<<endl<<"Reading OOP.txt...\n[CONTENT]: ";
    decrypt(oop_c,key,key_mod,middle_index);

    key=0;
    gen_key(pass,key,1);
    key_mod=0;
    gen_key_mod(pass,key_mod,1);

    middle_index =index(l_67);  // Start of the middle unit    
    cout<<endl<<endl<<"Reading 67.txt...\n[CONTENT]: ";
    decrypt(sixseven_c,key,key_mod,middle_index);

    key=0;
    gen_key(pass,key,1);
    key_mod=0;
    gen_key_mod(pass,key_mod,1);

    middle_index =index(l_end);  // Start of the middle unit    
    cout<<endl<<endl<<"Reading end.txt...\n[CONTENT]: ";
    decrypt(end_c,key,key_mod,middle_index);

    cout<<endl;
}




