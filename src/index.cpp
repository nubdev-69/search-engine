#include<index.h>

Index::Index(){
    fs::path dir=file_directory;
    if(fs::exists(dir) && fs::is_directory(dir)){
        for(const auto& files:fs::recursive_directory_iterator(dir)){
            if(fs::is_regular_file(files.path()))
                fileIndex.push_back(files.path());
        }
    }
}
vector<string> Index::get_file_location() const{
        return fileIndex;
}

int Index::indexOfFile(string s){
    return find(fileIndex.begin(),fileIndex.end(),s) - fileIndex.begin();
}