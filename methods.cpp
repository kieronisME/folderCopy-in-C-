#include "methods.hpp"
#include <iostream>
#include <direct.h> 
#include <string> 
#include <vector> 
#include <fstream>
#include <filesystem>
#include <algorithm>  
#include <cctype>     

void createConvoFolder(const char* root_folder_name, const char* sub_folder_name, const std::string& file_name, const std::string array[], size_t array_len){
    //grab data
    // look into a dir for a certain named file and then
    //move files
    // look into a dir for a certain file then move that file and its contents to a certain a location
    // stor in folders
    // const char* root_folder_name;
    // const char* sub_folder_name;
    // const std::string file_name;
    
    int root_check = mkdir(root_folder_name);

    if(!root_check){
        std::cout <<"\n Sucsessfully created root: <<" << root_folder_name << "\n";
        for (int i = {}; i < array_len; i++){
            std::string root_sub_path = std::string(root_folder_name) + "/" + std::string(sub_folder_name) + std::to_string(i);

            int sub_folder_check = mkdir(root_sub_path.c_str());
            if(!sub_folder_check){
                std::cout <<"\n Sucsessfully created path: <<" << root_sub_path << "\n";

                std::string Filepath = root_sub_path + "/" + file_name + std::to_string(i) + ".txt";
                std::ofstream outFile;
                outFile.open(Filepath);


                outFile << "this worked" << i ;
                outFile.close();
        
            } else {std::cout <<"\n Terminated: <<" << sub_folder_name << " could not be created";}
        }

    } else {std::cout <<"\n Terminated: <<" << root_folder_name << " could not be created\n";}
};

bool copyFile (const std::string& sourceFile,const std::string& destinationFolder){

    std::ifstream source(sourceFile, std::ios::binary);
    if (!source.is_open()){
        std::cout << "\n\nERROR: the source file " << sourceFile << " could not be opened\n";
        return false;
    }

    std::ofstream destination(destinationFolder, std::ios::binary);
    if (!destination.is_open()){
        std::cout << "\n\nERROR: the destination file " << destinationFolder << " could not be opened\n";
        return false;
    }
    destination << source.rdbuf();

    if(!source.good()){
        std::cout << "\n\nError: failure to copy during while reading source destination is: " << sourceFile << "\n";
        return false;
    }

    if(!destination.good()){
        std::cout << "\n\nError: failure to copy during while copying to destination. destination is: " << destinationFolder << "\n";
        return false;
    }

    std::cout << "\n------------------------------\nFile copied\n------------------------------\n";
    return true;
}

void copyFolder (std::string folderName,std::string destinationFolder){

    std::string targertBackslash = "\\";

    if (folderName.find(targertBackslash) == std::string::npos){
        std::cout <<"\n\nPermater 01 Error: function only excepts directory paths such as 'insert\\insert\\insert\\insert.txt'";
        return;
    } 

    if (destinationFolder.find(targertBackslash) == std::string::npos){
        std::cout <<"\n\nPermater 02 Error: function only excepts directory paths such as 'insert\\insert\\insert\\insert.txt'";
        return;
    } 






    //placeholder 
    // std::string defualtpath = std::filesystem::current_path().string() + "\\";

    int checkDest = mkdir(destinationFolder.c_str());
    int FolderexitanceState = {};
    int succsess = 1;
    int failure  = 2;

    // copy destination file checks 
    /*
        does it exist already? if so use that file
        does it exist already? if not then mkdir somehow failed end program 
    */
    if(checkDest != 0){
        std::cout << "\nERROR 01: creation of copy destination file was unsucessful. Checking if folder already exists...\n";
        FolderexitanceState = failure;
    }


    if (std::filesystem::exists(destinationFolder)){
        std::cout << "\nSUCSESS 01: folder " << destinationFolder <<" already exits, using existing folder";
        FolderexitanceState = succsess;
    }


    if(FolderexitanceState == failure){
        std::cout << "\nERROR 02: Folder "<< destinationFolder << " does not already exist, mkdir failed\n";
        return;
    }

    // creation of copy dest path
    // std::string copyDestinationFolder = defualtpath + destinationFolder;
    
    if(std::filesystem::exists(folderName)){
        std::cout << "\nCHECK: checking if " << folderName << " has files";

        // Is there files to copy
        bool hasAnyFiles = false;
        if (std::filesystem::is_empty(folderName)){
            std::cout <<"\n\nERROR 03: no files found in " << folderName << " available copy. Must insert folder with files ready to copy\n";
            return;
        }

 
        std::cout << "\nSUCSESS 02:  file found at path " << folderName;
        for (const auto& fileFound : std::filesystem::directory_iterator(folderName)){
            if (fileFound.is_regular_file()) {
                hasAnyFiles = true;
                if(hasAnyFiles == true){
                    std::cout << "\nSUCSESS 03: " << fileFound << " file found at path " << folderName;
                    break;
                }
            }
        }


        for(const auto& file : std::filesystem::directory_iterator(folderName)){
            std::string isFile = file.path().string();
            std::ifstream source(isFile, std::ios::binary);

            if (!source.is_open()){
                std::cout << "\n\nERROR 04: the source file " << isFile << " could not be opened and read\n";
                return;
            }
            std::cout << "\nSUCSESS 04: "<< isFile <<" has been read" ;

            //copy files
            std::string copyDestinationFile = destinationFolder + "\\" + file.path().filename().string();
            std::ofstream destination(copyDestinationFile, std::ios::binary);
            if (!destination.is_open()){
                std::cout << "\n\nERROR 05: the destination file " << copyDestinationFile << " could not be opened\n";
                return;
            }
            destination << source.rdbuf();
            std::cout << "\nSUCSESS 05: "<< isFile <<" has been copied to " << copyDestinationFile;

            source.close();
            destination.close();

            std::cout << "\n---------------------------------------------------------------------------------------------";
            std::cout << "\n                                         DONE";
            std::cout << "\n---------------------------------------------------------------------------------------------\n";
        }


    }else{
        std::cout << "\nERROR 06: no files found at path " << folderName <<"\n";
    }

}

