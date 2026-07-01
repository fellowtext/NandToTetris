#include<bits/stdc++.h>
using namespace std;

unordered_map<string,int> labelmap={

    
    {"R0", 0},  {"R1", 1},  {"R2", 2},  {"R3", 3},
    {"R4", 4},  {"R5", 5},  {"R6", 6},  {"R7", 7},
    {"R8", 8},  {"R9", 9},  {"R10", 10}, {"R11", 11},
    {"R12", 12}, {"R13", 13}, {"R14", 14}, {"R15", 15},
    
   
    {"SCREEN", 16384}, 
    {"KBD", 24576},  
    
    
    {"SP", 0},       
    {"LCL", 1},       
    {"ARG", 2},        
    {"THIS", 3},     
    {"THAT", 4}        
};

string translatedes(string des){
    static const unordered_map<string, string> destMap = {
        {"null", "000"}, {"M",   "001"}, {"D",   "010"}, {"MD",  "011"},
        {"A",    "100"}, {"AM",  "101"}, {"AD",  "110"}, {"AMD", "111"}
    };
    return destMap.at(des);
}

string translatejump(string jump ){
    static const unordered_map<string, string> jumpMap = {
        {"null", "000"}, {"JGT",  "001"}, {"JEQ",  "010"}, {"JGE",  "011"},
        {"JLT",  "100"}, {"JNE",  "101"}, {"JLE",  "110"}, {"JMP",  "111"}
    };
    return jumpMap.at(jump);
}

string translatecomp(string comp){
    string abit="0";
    for(auto it: comp){
        if(it=='M'){
            abit="1";
            for(int j=0;j<comp.size();j++){
                if(comp[j]=='M'){
                    comp[j]='A';
                }
            }
            break;
        }
    }
    static const unordered_map<string, string> compMap = {
        {"0",   "101010"}, {"1",   "111111"}, {"-1",  "111010"},
        {"D",   "001100"}, {"A",   "110000"}, {"!D",  "001101"},
        {"!A",  "110001"}, {"-D",  "001111"}, {"-A",  "110011"},
        {"D+1", "011111"}, {"A+1", "110111"}, {"D-1", "001110"},
        {"A-1", "110010"}, {"D+A", "000010"}, {"D-A", "010011"},
        {"A-D", "000111"}, {"D&A", "000000"}, {"D|A", "010101"}
    };
    return abit+ compMap.at(comp);
}

void parseCcommand(string cleanstr, string& dest, string&comp, string& jump){
    dest="";
    comp="";
    jump="";
    string remworking;
    bool found=false;
    for(int i=0;i<cleanstr.size();i++){
        if(cleanstr[i]=='='){
            found=true;
        }
        if(!found){
            dest.push_back(cleanstr[i]);
        }
        else if(found && cleanstr[i]!='='){
            remworking.push_back(cleanstr[i]);
        }
    }
    if(!found){
        dest="null";
        remworking=cleanstr;
    }
    found=false;
    for(int i=0;i<remworking.size();i++){
        if(remworking[i]==';'){
            found=true;
        }
        if(!found){
            comp.push_back(remworking[i]);
        }
        else if(found && remworking[i]!=';'){
            jump.push_back(remworking[i]);
        }
    }
    if(!found){
        jump="null";
    }
}

string translateCcommand(string cleanstring){
    string des,comp,jump;
    parseCcommand(cleanstring,des,comp,jump);
    string cbit= translatecomp(comp);
    string dbit= translatedes(des);
    string jbit= translatejump(jump);
    return "111"+ cbit+dbit+jbit;
}

string cleanLine(string rawline) {

    string s;
    for(int i=0;i<rawline.size();i++){
        if(i<rawline.size()-1 && rawline[i]=='/' && rawline[i+1]=='/'){
            break;
        }
        if(rawline[i]!=' ' && rawline[i]!='/' && rawline[i]!='\r' && rawline[i]!='\t'){
            s.push_back(rawline[i]);
        }
    }
    return s; 
}

string translateAcommand(string cleanstring){
    string newstring = cleanstring.substr(1);
    int n;
    if(!isdigit(newstring[0])){
        n= labelmap.at(newstring);
    }
    else{
        n = stoi(newstring);
    }
    string binarystring=bitset<16>(n).to_string();
    return binarystring;
}

enum Instructiontype{
    A_COMMAND,
    C_COMMAND,
    L_COMMAND
};



Instructiontype getInstructionType(string cleanstring){
    if(cleanstring[0]=='@'){
        return A_COMMAND;
    }
    else if(cleanstring[0]=='('){
        return L_COMMAND;
    }
    else{
        return C_COMMAND;
    }
}



int main() {
    string inputfilename;
    cin>>inputfilename;
    string outputfilename= inputfilename+".hack";
    inputfilename+=".asm";
    
    ifstream passfile1(inputfilename);
    int romaddress=0;
    string line1;
    while(getline(passfile1,line1)){
        string cleaned= cleanLine(line1);
        if(cleaned.empty()){
            continue;
        }
        Instructiontype type = getInstructionType(cleaned);
        if(type==L_COMMAND){
            string label="";
            for(int i=1;i<cleaned.size()-1;i++){
                label.push_back(cleaned[i]);
            }
            labelmap[label]=romaddress;
        }
        else{
            romaddress++;
        }
    }
    passfile1.close();
    

    ifstream inputFile(inputfilename); 
    ofstream outputfile(outputfilename,ios::binary);

    if (!inputFile.is_open()) {
        cerr << "The file didn't open" << endl;
        return 1;
    }
    if (!outputfile.is_open()) {
        cerr << "Could not create Add.hack!" << endl;
        return 1;
    }
    string line;
    bool isfirstline=true;
    while (getline(inputFile, line)) {
        string cleaned = cleanLine(line);
        if (cleaned.empty()) {
            continue;
        }
        Instructiontype type = getInstructionType(cleaned);
        
        if (type == A_COMMAND) {
            cout << cleaned << " is an A-COMMAND" << endl;
            string binarystring= translateAcommand(cleaned);
            if(isfirstline){
                outputfile<<binarystring;
                isfirstline=false;
            }
            else{
                outputfile<<"\n"<<binarystring;
            }
        } 
        else if (type == L_COMMAND) {
            cout << cleaned << " is an L-COMMAND" << endl;
        } 
        else if (type == C_COMMAND) {
            cout << cleaned << " is a C-COMMAND" << endl;
            string binarystring=translateCcommand(cleaned);
            if(isfirstline){
                outputfile<<binarystring;
                isfirstline=false;
            }
            else{
                outputfile<<"\n"<<binarystring;
            }
        }
    }

    inputFile.close();
    outputfile.close();
    cout<<"completed";
    return 0;
}