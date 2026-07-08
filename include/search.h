#ifndef SEARCH_H
#define SEARCH_H
#include<index.h>
#include<string>
#include<unordered_map>
#include<unordered_set>
#include<vector>

using namespace std;


class Search{
private:
    unordered_map<string,unordered_map<int,vector<pair<int,int>>>> dict; //word distionary contains word, file no, line no and pos.
    vector<string> file_location;
    void wordindex();
    string remove_characters(string s);
    unordered_set<string> commonwords;
public:
    Search();
    void search(string s);
    void adv_srch(string s);
    void adv_search(string s);
};


#endif