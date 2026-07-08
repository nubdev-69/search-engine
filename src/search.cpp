#include<search.h>
#include<iostream>
#include<sstream>
#include<fstream>
#include<filesystem>
#include<utility>

namespace fs = std::filesystem;
using namespace std;

string Search::remove_characters(string s){
    string res;
    for(char x:s){
        if(isalpha(x)|| x==' ') res+=tolower(x);
    }
    return res;
}

Search::Search(){
    Index index;
    file_location=index.get_file_location();
    commonwords={
    "the", "a", "an", "is", "am", "are", "was", "were", "be", "been",
    "to", "of", "in", "on", "at", "by", "for", "with", "and", "or",
    "but", "not", "it", "its", "this", "that", "these", "those",
    "he", "she", "they", "we", "you", "i", "me", "my", "his", "her",
    "what", "when", "where", "who", "how", "do", "did", "have", "has"
    };
    wordindex();
}

void Search::wordindex(){

    for(int i=0;i<file_location.size();i++){
        ifstream file(file_location[i]);
        if(file.is_open()){
            string line;
            int lineno=0;
            while(getline(file,line)){
                lineno++;
                line=remove_characters(line);
                istringstream iss(line);
                string word;
                int wordpos=0;
                while(iss >> word){
                    if(word.length()<2 || commonwords.find(word)!=commonwords.end()) continue;
                    dict[word][i].push_back({lineno,wordpos});
                    wordpos++;
                }
            }
            file.close();
        }else{
            cout<<"--> Error, Can't open file " << file_location[i]<< " <--\n";
        }
    }
}

void Search::search(string s){
    if(s.length()==1){ 
        cout<<" Search for words with length more than 1"<<endl;
    }else if(commonwords.find(s)!=commonwords.end()){
        cout<<"This is a common word that are found in every files, search for something else"<<endl;
    }else if(dict.find(s)!=dict.end()){
        for(auto& [fileno, positions] : dict[s]){
        for(auto& x : positions){
            cout << "File: " << file_location[fileno] 
                 << " | Line: " << x.first 
                 << " | Pos: " << x.second << "\n";
        }
    }
    }else{
        cout<<"No matching word found"<<endl;
    }
}