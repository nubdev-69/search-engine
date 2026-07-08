#ifndef INDEX_H
#define INDEX_H
#include<filesystem>
#include<unordered_map>
#include<string>
#include<vector>
#include<algorithm>
#include<iostream>
using namespace std;
namespace fs=std::filesystem;

class Index{
private:
    string file_directory="files";
    vector<string> fileIndex;
public:
    Index();
    vector<string> get_file_location() const;
    int indexOfFile(string s); //return where files are in vector.
};
#endif