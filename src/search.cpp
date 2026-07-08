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

struct pair_hash {
    template <class T1, class T2>
    std::size_t operator () (const std::pair<T1, T2>& p) const {
        auto h1 = std::hash<T1>{}(p.first);
        auto h2 = std::hash<T2>{}(p.second);
        // Combine the two hashes (using a standard bit-shifting formula)
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

pair<bool,int> is_adjecent(int a, int b,int size){
    return {abs(a-b)<size,min(a,b)};
}
void Search::adv_search(string s){
    vector<string> words;
    string word;
    istringstream iss(s);
    while(iss>>word){
        words.push_back(word);
    }

    unordered_map<string,unordered_map<pair<int,int>,int,pair_hash>> wordinstances;
    unordered_set<pair<int,int>,pair_hash> set;
    // for(string x:words){
    //     if(dict.find(x)!=dict.end()){
    //         for(auto& [fileno,position]:dict[x]){
    //             for(auto& y:position){
    //                 wordinstances[x][{fileno,y.first}]=y.second;
    //                 set.insert({fileno,y.first});
    //             }
    //         }
    //     }
    // }
    string prev;
    for(string x:words){
        if(dict.find(x)!=dict.end()){
            for(auto& [fileno,position]:dict[x]){
                for(auto& y:position){
                    if(!prev.empty()){
                        if(set.count({fileno,y.first})){
                            auto l=is_adjecent(wordinstances[prev][{fileno,y.first}],wordinstances[x][{fileno,y.first}],words.size());
                            if(wordinstances.find(prev)!=wordinstances.end() && 
                            l.first){
                                auto node=wordinstances.extract(prev);
                                if(!node.empty()){
                                    auto t=prev+' '+x;
                                    node.key()=t;
                                    wordinstances.insert(std::move(node));
                                    wordinstances[t][{fileno,y.first}]=l.second;
                                    continue;
                                }
                            }else{
                                continue;
                            }
                        }
                    }
                    wordinstances[x][{fileno,y.first}]=y.second;
                    set.insert({fileno,y.first});
                }
            }
        }
        prev=x;
    }
    if(wordinstances.size()>=1){
        for(auto&[word,position]:wordinstances){
        for(auto&[filepsoition,wordpos]:position){
            cout<<word<<" found at file "<<file_location[filepsoition.first]<<" | Line: "<<filepsoition.second<<" | Pos: "<<wordpos<<endl;
        }
    }
    }else{
        cout<<"No matching words found"<<endl;
    }
}