#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdio>
#include <filesystem>
#include <cstdint>
#include <cstring>//requried for linux

#include "KPMDX.h"
#include "DKM.h"
#include "conv.h"

using namespace std;
namespace fs = filesystem;

int main() {
    ifstream pathfile("in.txt");
    vector<string> mdxpaths;

    if (pathfile.is_open()) {
        string line;
        int numFrames = -1;
        while (getline(pathfile, line)) {
            ifstream inFile(line, ios::binary);
            if (!inFile.is_open()) {
                cout << "Error: Could not open input file." << endl;
                return 1;
            }
            char ident[4];
            inFile.read(ident, 4);
            int versionnum;
            inFile.read(reinterpret_cast<char*>(&versionnum), sizeof(versionnum));
            inFile.seekg(36);
            int CurrentNumFrames;
            inFile.read(reinterpret_cast<char*>(&CurrentNumFrames), sizeof(CurrentNumFrames));
            if (!(memcmp(ident, "IDPX", 4) == 0 && versionnum == 4)) {
                cout << "Error: File " << line << " has invalid ident and version numbers: " << string(ident, 4) << " and " << versionnum << endl;
                return 1;
            }
            if (numFrames == -1) numFrames = CurrentNumFrames;
            else if (numFrames != CurrentNumFrames){
                cout << "Error: File " << line << " has " << CurrentNumFrames << " frames, but expected " << numFrames << endl;
                return 1;
            }
            mdxpaths.push_back(line);
        }
        pathfile.close();
        cout << "Path file loaded. Parsing MDX files..." << endl;
        WriteDKM(InsertMDX2DKM(mdxpaths));
    }
    else {
        cerr << "Unable to open the paths file. Please create an \"in.txt\" file in the exe's directory and put paths to MDX files in there."<< endl;
        return 1;
    }

    


    /*fs::path filePath(argv[1]);
    for (const auto& l : mdxpaths) {
        cout << l << endl;
    }
    string extension = filePath.extension().string();
    for (auto& c : extension) c = tolower(c);

    if (extension == ".md2") {
        cout << "Processing MD2 file..." << endl;
        fs::path outPath = filePath;
        outPath.replace_extension(".dkm");

        ifstream inFile(filePath, ios::binary);
        if (!inFile.is_open()) {
            cout << "Error: Could not open input file." << endl;
            return 1;
        }

        char ident[4];
        inFile.read(ident, 4);
        int versionnum;
        inFile.read(reinterpret_cast<char*>(&versionnum), sizeof(versionnum));
        inFile.close();

        if (memcmp(ident, "IDP2", 4) == 0 && versionnum == 8) {
            cout << "Identified Quake 2 model file: " << string(ident, 4) << " and " << versionnum << endl;
            WriteDKM(outPath, ConvertMD2toDKM(ParseQ2MD2(filePath)));
        }
        else {
            cout << "Error: Invalid ident and version numbers: " << string(ident, 4) << " and " << versionnum << endl;
            return 1;
        }
    }
    else {
        cout << "Unsupported file extension: " << filePath.extension() << endl;
    }*/

    return 0;
}
