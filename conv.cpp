#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdio>
#include <filesystem>
#include <cstdint>
#include <cctype>
#include <limits>
#include <cstring>//requried for linux

#include "KPMDX.h"
#include "DKM.h"

using namespace std;
namespace fs = filesystem;

struct realVertex_t
{
    float x;
    float y;
    float z;
    uint8_t lightNormalIndex;
};
struct realFrame_t
{
    char name[16];
    vector <realVertex_t> vertices;
};

DKM_file InsertMDX2DKM(const vector<string>& mdxpaths) {
    DKM_file NewDKM;
    NewDKM.header.version = 1;
    NewDKM.header.origin[0] = 0;
    NewDKM.header.origin[1] = 0;
    NewDKM.header.origin[2] = 0;
    NewDKM.header.numVertices = 0;
    NewDKM.header.numTexCoords = 0;
    vector <realFrame_t> RealFrames;
    for (int i = 0; i < mdxpaths.size(); i++) {
        ifstream inFile(mdxpaths[i], ios::binary);
        cout << "Opening: " << mdxpaths[i] << endl;
        kp_mdx_header_t MDXHeader;
        inFile.read(reinterpret_cast<char*>(&MDXHeader.magic), sizeof(MDXHeader.magic));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.version), sizeof(MDXHeader.version));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.skinWidth), sizeof(MDXHeader.skinWidth));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.skinHeight), sizeof(MDXHeader.skinHeight));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.frameSize), sizeof(MDXHeader.frameSize));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.numSkins), sizeof(MDXHeader.numSkins));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.numVertices), sizeof(MDXHeader.numVertices));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.numTriangles), sizeof(MDXHeader.numTriangles));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.numGlCommands), sizeof(MDXHeader.numGlCommands));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.numFrames), sizeof(MDXHeader.numFrames));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.numSfxDefines), sizeof(MDXHeader.numSfxDefines));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.numSfxEntries), sizeof(MDXHeader.numSfxEntries));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.numSubObjects), sizeof(MDXHeader.numSubObjects));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.offsetSkins), sizeof(MDXHeader.offsetSkins));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.offsetTriangles), sizeof(MDXHeader.offsetTriangles));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.offsetFrames), sizeof(MDXHeader.offsetFrames));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.offsetGlCommands), sizeof(MDXHeader.offsetGlCommands));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.offsetVertexInfo), sizeof(MDXHeader.offsetVertexInfo));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.offsetSfxDefines), sizeof(MDXHeader.offsetSfxDefines));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.offsetSfxEntries), sizeof(MDXHeader.offsetSfxEntries));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.offsetBBoxFrames), sizeof(MDXHeader.offsetBBoxFrames));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.offsetDummyEnd), sizeof(MDXHeader.offsetDummyEnd));
        inFile.read(reinterpret_cast<char*>(&MDXHeader.offsetEnd), sizeof(MDXHeader.offsetEnd));

        if (MDXHeader.offsetSkins < MDXHeader.offsetTriangles &&
            MDXHeader.offsetTriangles < MDXHeader.offsetFrames &&
            MDXHeader.offsetFrames < MDXHeader.offsetGlCommands &&
            MDXHeader.offsetGlCommands < MDXHeader.offsetVertexInfo &&
            MDXHeader.offsetVertexInfo <= MDXHeader.offsetSfxDefines &&
            MDXHeader.offsetSfxDefines <= MDXHeader.offsetSfxEntries &&
            MDXHeader.offsetSfxEntries <= MDXHeader.offsetBBoxFrames &&
            MDXHeader.offsetBBoxFrames <= MDXHeader.offsetDummyEnd &&
            MDXHeader.offsetDummyEnd <= MDXHeader.offsetEnd) {
            cout << "Offsets are in ascending order." << endl;
        }
        else {
            cout << "WARNING: Offsets are NOT in ascending order." << endl;
            cout << "header.offsetSkins: " << MDXHeader.offsetSkins << endl;
            cout << "header.offsetTriangles: " << MDXHeader.offsetTriangles << endl;
            cout << "header.offsetFrames: " << MDXHeader.offsetFrames << endl;
            cout << "header.offsetGlCommands: " << MDXHeader.offsetGlCommands << endl;
            cout << "header.offsetVertexInfo: " << MDXHeader.offsetVertexInfo << endl;
            cout << "header.offsetSfxDefines: " << MDXHeader.offsetSfxDefines << endl;
            cout << "header.offsetSfxEntries: " << MDXHeader.offsetSfxEntries << endl;
            cout << "header.offsetBBoxFrames: " << MDXHeader.offsetBBoxFrames << endl;
            cout << "header.offsetDummyEnd: " << MDXHeader.offsetDummyEnd << endl;
            cout << "header.offsetEnd: " << MDXHeader.offsetEnd << endl;
        }

        inFile.seekg(MDXHeader.offsetSkins);
        char newskin[64];
        inFile.read(newskin, 64);
        NewDKM.skinpaths.emplace_back(newskin);

        inFile.seekg(MDXHeader.offsetTriangles);
        for (int j = 0; j < MDXHeader.numTriangles; j++) {
            dkm_triangle_t newtriangle;
            newtriangle.surfaceIndex = i;
            newtriangle.num_uvframes = 1;
            inFile.read(reinterpret_cast<char*>(&newtriangle.vertexIndices[0]), sizeof(newtriangle.vertexIndices[0]));
            inFile.read(reinterpret_cast<char*>(&newtriangle.vertexIndices[1]), sizeof(newtriangle.vertexIndices[1]));
            inFile.read(reinterpret_cast<char*>(&newtriangle.vertexIndices[2]), sizeof(newtriangle.vertexIndices[2]));
            inFile.read(reinterpret_cast<char*>(&newtriangle.textureIndices[0]), sizeof(newtriangle.textureIndices[0]));
            inFile.read(reinterpret_cast<char*>(&newtriangle.textureIndices[1]), sizeof(newtriangle.textureIndices[1]));
            inFile.read(reinterpret_cast<char*>(&newtriangle.textureIndices[2]), sizeof(newtriangle.textureIndices[2]));
            newtriangle.vertexIndices[0] += NewDKM.header.numVertices;
            newtriangle.vertexIndices[1] += NewDKM.header.numVertices;
            newtriangle.vertexIndices[2] += NewDKM.header.numVertices;
            newtriangle.textureIndices[0] += NewDKM.header.numTexCoords;
            newtriangle.textureIndices[1] += NewDKM.header.numTexCoords;
            newtriangle.textureIndices[2] += NewDKM.header.numTexCoords;
            NewDKM.triangles.push_back(newtriangle);
        }

        //if (i == 0) NewDKM.frames.resize(MDXHeader.numFrames);
        inFile.seekg(MDXHeader.offsetFrames);
        if (i == 0) {
            for (int j = 0; j < MDXHeader.numFrames; j++) {
                realFrame_t newRF;
                kp_mdx_frame_t newframe;
                inFile.read(reinterpret_cast<char*>(&newframe.scale[0]), sizeof(newframe.scale[0]));
                inFile.read(reinterpret_cast<char*>(&newframe.scale[1]), sizeof(newframe.scale[1]));
                inFile.read(reinterpret_cast<char*>(&newframe.scale[2]), sizeof(newframe.scale[2]));
                inFile.read(reinterpret_cast<char*>(&newframe.translate[0]), sizeof(newframe.translate[0]));
                inFile.read(reinterpret_cast<char*>(&newframe.translate[1]), sizeof(newframe.translate[1]));
                inFile.read(reinterpret_cast<char*>(&newframe.translate[2]), sizeof(newframe.translate[2]));
                inFile.read(newRF.name, 16);
                for (int k = 0; k < MDXHeader.numVertices; k++) {
                    kp_mdx_triangleVertex_t newvert;
                    realVertex_t newRV;
                    inFile.read(reinterpret_cast<char*>(&newvert.vertex[0]), sizeof(newvert.vertex[0]));
                    inFile.read(reinterpret_cast<char*>(&newvert.vertex[1]), sizeof(newvert.vertex[1]));
                    inFile.read(reinterpret_cast<char*>(&newvert.vertex[2]), sizeof(newvert.vertex[2]));
                    inFile.read(reinterpret_cast<char*>(&newRV.lightNormalIndex), sizeof(newRV.lightNormalIndex));
                    newRV.x = newvert.vertex[0] * newframe.scale[0] + newframe.translate[0];
                    newRV.y = newvert.vertex[1] * newframe.scale[1] + newframe.translate[1];
                    newRV.z = newvert.vertex[2] * newframe.scale[2] + newframe.translate[2];
                    newRF.vertices.push_back(newRV);
                }
                RealFrames.push_back(newRF);
            }
        }
        else {
            for (int j = 0; j < MDXHeader.numFrames; j++) {
                kp_mdx_frame_t newframe;
                inFile.read(reinterpret_cast<char*>(&newframe.scale[0]), sizeof(newframe.scale[0]));
                inFile.read(reinterpret_cast<char*>(&newframe.scale[1]), sizeof(newframe.scale[1]));
                inFile.read(reinterpret_cast<char*>(&newframe.scale[2]), sizeof(newframe.scale[2]));
                inFile.read(reinterpret_cast<char*>(&newframe.translate[0]), sizeof(newframe.translate[0]));
                inFile.read(reinterpret_cast<char*>(&newframe.translate[1]), sizeof(newframe.translate[1]));
                inFile.read(reinterpret_cast<char*>(&newframe.translate[2]), sizeof(newframe.translate[2]));
                inFile.read(newframe.name, 16);//discarded
                for (int k = 0; k < MDXHeader.numVertices; k++) {
                    kp_mdx_triangleVertex_t newvert;
                    realVertex_t newRV;
                    inFile.read(reinterpret_cast<char*>(&newvert.vertex[0]), sizeof(newvert.vertex[0]));
                    inFile.read(reinterpret_cast<char*>(&newvert.vertex[1]), sizeof(newvert.vertex[1]));
                    inFile.read(reinterpret_cast<char*>(&newvert.vertex[2]), sizeof(newvert.vertex[2]));
                    inFile.read(reinterpret_cast<char*>(&newRV.lightNormalIndex), sizeof(newRV.lightNormalIndex));
                    newRV.x = newvert.vertex[0] * newframe.scale[0] + newframe.translate[0];
                    newRV.y = newvert.vertex[1] * newframe.scale[1] + newframe.translate[1];
                    newRV.z = newvert.vertex[2] * newframe.scale[2] + newframe.translate[2];
                    RealFrames[j].vertices.push_back(newRV);
                }
            }
        }
        

        inFile.seekg(MDXHeader.offsetGlCommands);
        while (true) {
            int command;
            inFile.read(reinterpret_cast<char*>(&command), sizeof(int));

            if (command == 0) break; // End of commands

            dkm_glCommand_t cmd;
            cmd.count = command;
            int numVerts = abs(command);
            inFile.read(reinterpret_cast<char*>(&cmd.skinIndex), sizeof(cmd.skinIndex));//this is just to skip one int
            cmd.skinIndex = i;
            cmd.surfIndex = i;
            for (int j = 0; j < numVerts; j++) {
                dkm_glCommandVertex_t v;
                inFile.read(reinterpret_cast<char*>(&v.s), sizeof(float));
                inFile.read(reinterpret_cast<char*>(&v.t), sizeof(float));
                inFile.read(reinterpret_cast<char*>(&v.vertexIndex), sizeof(int));
                v.vertexIndex += NewDKM.header.numVertices;
                cmd.vertices.push_back(v);
                dkm_textureCoordinate_t tc;
                tc.s = v.s * MDXHeader.skinWidth;
                tc.t = v.t * MDXHeader.skinHeight;
                NewDKM.UV.push_back(tc);

            }
            NewDKM.GLCommands.push_back(cmd);
        }
        if (MDXHeader.offsetVertexInfo == inFile.tellg()) cout << "Vertex Info offset reached successfully." << endl;
        else cout << "Warning: Offset mismatch with Vertex Info: " << inFile.tellg() << " vs " << MDXHeader.offsetVertexInfo << endl;
        inFile.close();

        dkm_surface_t NewSurfDef;
        fs::path p(mdxpaths[i]);
        NewSurfDef.name = p.stem().string();
        NewSurfDef.flags = 0;
        NewSurfDef.skinIndex = i;
        NewSurfDef.skinWidth = MDXHeader.skinWidth;
        NewSurfDef.skinHeight = MDXHeader.skinHeight;
        NewSurfDef.numUVframes = 1;
        NewDKM.surfaces.push_back(NewSurfDef);

        if (i == 0) {
            string currentSeqName = RealFrames[0].name;
            while (!currentSeqName.empty() && (isdigit(static_cast<unsigned char>(currentSeqName.back())) || currentSeqName.back() == '_'))
                currentSeqName.pop_back();
            int startIndex = 0;
            for (int j = 1; j < RealFrames.size(); j++) {
                string baseName = RealFrames[j].name;
                while (!baseName.empty() && (isdigit(static_cast<unsigned char>(baseName.back())) || baseName.back() == '_'))
                    baseName.pop_back();
                if (baseName != currentSeqName) {
                    dkm_animSeq_t seq;
                    seq.name = currentSeqName;
                    seq.startFrame = startIndex;
                    seq.endFrame = j - 1;
                    NewDKM.sequences.push_back(seq);
                    currentSeqName = baseName;
                    startIndex = j;
                }
            }
            dkm_animSeq_t finalSeq;
            finalSeq.name = currentSeqName;
            finalSeq.startFrame = startIndex;
            finalSeq.endFrame = static_cast<int>(RealFrames.size()) - 1;
            NewDKM.sequences.push_back(finalSeq);
            NewDKM.header.numSequences = NewDKM.sequences.size();
        }
        NewDKM.header.numVertices += MDXHeader.numVertices;
        NewDKM.header.numTexCoords = NewDKM.UV.size();
    }
    cout << "All models parsed. Adjusting the DKM..." << endl;
    NewDKM.header.numSkins = NewDKM.skinpaths.size();
    NewDKM.header.numTriangles = NewDKM.triangles.size();
    NewDKM.header.numSurfaces = NewDKM.surfaces.size();
    NewDKM.header.frameSize = NewDKM.header.numVertices * 4 + 40;
    NewDKM.header.numGlCommands = 0;
    for (const auto& g : NewDKM.GLCommands) {
        NewDKM.header.numGlCommands += 3;
        NewDKM.header.numGlCommands += (g.vertices.size() * 3);
    }
    NewDKM.header.numGlCommands++;

    for (const auto& RF : RealFrames) {
        dkm_frame_t newframe;
        strncpy(newframe.name, RF.name, 16);
        float MaxX = numeric_limits<float>::min();
        float MaxY = numeric_limits<float>::min();
        float MaxZ = numeric_limits<float>::min();
        float MinX = numeric_limits<float>::max();
        float MinY = numeric_limits<float>::max();
        float MinZ = numeric_limits<float>::max();
        for (const auto& RV : RF.vertices) {
            if (RV.x > MaxX) MaxX = RV.x;
            if (RV.y > MaxY) MaxY = RV.y;
            if (RV.z > MaxZ) MaxZ = RV.z;
            if (RV.x < MinX) MinX = RV.x;
            if (RV.y < MinY) MinY = RV.y;
            if (RV.z < MinZ) MinZ = RV.z;
        }
        newframe.translate[0] = MinX;
        newframe.translate[1] = MinY;
        newframe.translate[2] = MinZ;
        newframe.scale[0] = (MaxX - MinX) / 255;
        newframe.scale[1] = (MaxY - MinY) / 255;
        newframe.scale[2] = (MaxZ - MinZ) / 255;
        for (const auto& RV : RF.vertices) {
            dkm_triangleVertex_t newvert;
            newvert.vertex[0] = (RV.x - newframe.translate[0]) / newframe.scale[0];
            newvert.vertex[1] = (RV.y - newframe.translate[1]) / newframe.scale[1];
            newvert.vertex[2] = (RV.z - newframe.translate[2]) / newframe.scale[2];
            newvert.lightNormalIndex = RV.lightNormalIndex;
            newframe.vertices.push_back(newvert);
        }
        NewDKM.frames.push_back(newframe);
    }
    NewDKM.header.numFrames = NewDKM.frames.size();

    return NewDKM;
}

void WriteDKM(DKM_file NewDKM) {
    try {
        ofstream outFile("out.dkm", ios::binary);
        if (!outFile.is_open()) {
            cout << "Error: Could not open output file." << endl;
            return;
        }
        cout << "DKM ready. Time to export..." << endl;
        outFile.write("DKMD", 4);
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.version), sizeof(NewDKM.header.version));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.origin), sizeof(NewDKM.header.origin));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.frameSize), sizeof(NewDKM.header.frameSize));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.numSkins), sizeof(NewDKM.header.numSkins));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.numVertices), sizeof(NewDKM.header.numVertices));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.numTexCoords), sizeof(NewDKM.header.numTexCoords));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.numTriangles), sizeof(NewDKM.header.numTriangles));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.numGlCommands), sizeof(NewDKM.header.numGlCommands));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.numFrames), sizeof(NewDKM.header.numFrames));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.numSurfaces), sizeof(NewDKM.header.numSurfaces));
        for (int i = 0; i < 28; i++) outFile.write("X", 1);
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.numSequences), sizeof(NewDKM.header.numSequences));
        for (int i = 0; i < 4; i++) outFile.write("X", 1);
            
        NewDKM.header.offsetSkins = outFile.tellp();
        for (const auto& s : NewDKM.skinpaths) {
            char name[64] = { 0 };
            string sName = s;
            strncpy(name, sName.c_str(), 63);
            outFile.write(name, 64);
        }

        NewDKM.header.offsetTexCoords = outFile.tellp();
        for (auto& uv : NewDKM.UV) {
            outFile.write(reinterpret_cast<char*>(&uv.s), sizeof(uv.s));
            outFile.write(reinterpret_cast<char*>(&uv.t), sizeof(uv.t));
        }

        NewDKM.header.offsetTriangles = outFile.tellp();
        for (auto& tri : NewDKM.triangles) {
            outFile.write(reinterpret_cast<char*>(&tri.surfaceIndex), sizeof(tri.surfaceIndex));
            outFile.write(reinterpret_cast<char*>(&tri.num_uvframes), sizeof(tri.num_uvframes));
            outFile.write(reinterpret_cast<char*>(&tri.vertexIndices), sizeof(tri.vertexIndices));
            outFile.write(reinterpret_cast<char*>(&tri.textureIndices), sizeof(tri.textureIndices));
        }

        NewDKM.header.offsetFrames = outFile.tellp();
        for (auto& f : NewDKM.frames) {
            outFile.write(reinterpret_cast<char*>(&f.scale), sizeof(f.scale));
            outFile.write(reinterpret_cast<char*>(&f.translate), sizeof(f.translate));
            char name[16] = { 0 };
            string sName = f.name;
            strncpy(name, sName.c_str(), 15);
            outFile.write(name, 16);
            for (auto& v : f.vertices) {
                outFile.write(reinterpret_cast<char*>(&v.vertex), sizeof(v.vertex));
                outFile.write(reinterpret_cast<char*>(&v.lightNormalIndex), sizeof(v.lightNormalIndex));
            }
        }

        NewDKM.header.offsetGlCommands = outFile.tellp();
        for (auto& g : NewDKM.GLCommands) {
            outFile.write(reinterpret_cast<char*>(&g.count), sizeof(g.count));
            outFile.write(reinterpret_cast<char*>(&g.skinIndex), sizeof(g.skinIndex));
            outFile.write(reinterpret_cast<char*>(&g.surfIndex), sizeof(g.surfIndex));
            for (auto& v : g.vertices) {
                outFile.write(reinterpret_cast<char*>(&v.vertexIndex), sizeof(v.vertexIndex));
                outFile.write(reinterpret_cast<char*>(&v.s), sizeof(v.s));
                outFile.write(reinterpret_cast<char*>(&v.t), sizeof(v.t));
            }
        }
        outFile.write("\0\0\0\0", 4);
        
        NewDKM.header.offsetSurfaces = outFile.tellp();
        for (auto& s : NewDKM.surfaces) {
            char name[32] = { 0 };
            strncpy(name, s.name.c_str(), 31);
            outFile.write(name, 32);
            outFile.write(reinterpret_cast<char*>(&s.flags), sizeof(s.flags));
            outFile.write(reinterpret_cast<char*>(&s.skinIndex), sizeof(s.skinIndex));
            outFile.write(reinterpret_cast<char*>(&s.skinWidth), sizeof(s.skinWidth));
            outFile.write(reinterpret_cast<char*>(&s.skinHeight), sizeof(s.skinHeight));
            outFile.write(reinterpret_cast<char*>(&s.numUVframes), sizeof(s.numUVframes));
        }

        NewDKM.header.offsetSequences = outFile.tellp();
        for (auto& as : NewDKM.sequences) {
            char name[16] = { 0 };
            strncpy(name, as.name.c_str(), 15);
            outFile.write(name, 16);
            outFile.write(reinterpret_cast<char*>(&as.startFrame), sizeof(as.startFrame));
            outFile.write(reinterpret_cast<char*>(&as.endFrame), sizeof(as.endFrame));
        }

        NewDKM.header.offsetEnd = outFile.tellp();

        outFile.seekp(52);
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.offsetSkins), sizeof(NewDKM.header.offsetSkins));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.offsetTexCoords), sizeof(NewDKM.header.offsetTexCoords));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.offsetTriangles), sizeof(NewDKM.header.offsetTriangles));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.offsetFrames), sizeof(NewDKM.header.offsetFrames));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.offsetGlCommands), sizeof(NewDKM.header.offsetGlCommands));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.offsetSurfaces), sizeof(NewDKM.header.offsetSurfaces));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.offsetEnd), sizeof(NewDKM.header.offsetEnd));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.numSequences), sizeof(NewDKM.header.numSequences));
        outFile.write(reinterpret_cast<char*>(&NewDKM.header.offsetSequences), sizeof(NewDKM.header.offsetSequences));

        outFile.close();
        cout << "out.dkm created successfully." << endl;

    }
    catch (exception& e) {
        cout << "Failed to write file. Error: " << e.what() << endl;
    }
}
