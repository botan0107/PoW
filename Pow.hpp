#include "strt"
#include <vector>
#include <sstream>

std::string merkle_tree(std::string dt_,int num){
    strt.dt=dt_;
    std::vector <std::string> TX;
    std::stringstream s(strt.dt);
    std::string tmp1="";
    std::string tmp2="";
    for(int i=0;i<num;i++){
        for(int j=0;j<265;j++){
            s>>tmp1;
            tmp2+=tmp1;
        }
        TX.push_back(tmp2);
        tmp2="";
    }
    if(TX.size()%2){
        
    }
    else{
        
    }
}
std::string sha256(std::string str){
	std::string cmd="echo \""+str+"\" | openssl dgst -sha256";
    FILE * f=popen(cmd.c_str(),"r");
	char buffer[100];
	fgets(buffer,sizeof(buffer),f);
	pclose(f);
	return std::string(buffer+17,64);
}
