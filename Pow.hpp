#include "strt"
#include <vector>
#include <sstream>
#include <ctime>
#include <string>
#include <fstream>

namespace botan{
class Header{
public:
	unsigned char version[4]={0};
	unsigned char prev_hash[32]="00000000000000000000000000000000";
	unsigned char merkle_root[32];
	unsigned char timestamp[4];
	unsigned char target[4]={0xff,0xff,0xdf,0x00};  //traget,nonce는 리틀엔디언 방식
	unsigned char nonce[4]={0};
	unsinged char header_b[80];
	void init(){
		for(int i=0;i<80;i++){
			if(i<=3)
				header_b[i]=version[i];
			else if(i<=35)
				header_b[i]=prev_hash[i-4];
			else if(i<=67)
				header_b[i]=merkle_root[i-36];
			else if(i<=71)
				header_b[i]=timestamp[i-68];
			else if(i<=75)
				header_b[i]=target[i-72];
			else if(i<=79)
				header_b[i]=nonce[i-76];
		}
	}
};
void operator|(Header& other, int idx) {
    other.nonce[idx] += 1;
}
}
void solve(Header& other){
	std::ostream out("./node1/Header.bin",std::ios::binary);
	int i=0;
	int j=0;//처음에는 nonce올리지 않기위함
	for(char c:other.nonce){
		i=0;
		if(j==0)
			j++;
			break;
		if(c=0xff){
			i++;
			continue;
		}
		else{
			other|i; //nonce수정객체 | nonce인덱스
			break;
		}
		
	}
	out.seekp(0, std::ios::beg);
	out.write(reinterpret_cast<const char*>(other.header_b),sizeof(other.header_b));
    FILE * f=popen("openssl dgst -sha256 Header.bin","r");
	char buffer[100];
	fgets(buffer,sizeof(buffer),f);
	pclose(f);
	return std::string(buffer+17,64);
}
std::string sha256(std::string str){
	std::string cmd="echo \""+str+"\" | openssl dgst -sha256";
    FILE * f=popen(cmd.c_str(),"r");
	char buffer[100];
	fgets(buffer,sizeof(buffer),f);
	pclose(f);
	return std::string(buffer+17,64);
}
std::string sha32(std::string str){
	std::string cmd="echo \""+str+"\" | openssl dgst -sha256";
		FILE * f=popen(cmd.c_str(),"r");
		char buffer[100];
		fgets(buffer,sizeof(buffer),f);
		pclose(f);
		return std::string(buffer+17,64).substr(0,8);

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
	int j;
	while(TX.size()!=1){
		if((TX.size()%2)!=0){ //odd
			TX.push_back(TX[TX.size()-1]);
		}
		j=TX.size()/2;
    	for(int i=0;i<j;i++){
			tmp1=sha256(TX[TX.size()-1]+TX[TX.size()-2]);
			TX.pop_back();
			TX.pop_back();
			TX.insert(TX.begin(), tmp1);
    	}
	}
	return TX[0];
}
}
