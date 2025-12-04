#pragma once
#include<fbxsdk.h>
#include<string>

struct vert {
	vert() { };
	vert(float inx, float iny, float inz) : x(inx), y(iny), z(inz){};
	
	float x;
	float y;
	float z;
};

class MyFBXManager {
public:

	bool Init();
	bool Load(const char* filename);
	void print();

	bool SaveAllToTxt();

	void WriteNodeRecursive(FbxNode* node, std::ofstream& ofs, int depth);

	void WriteMesh(FbxMesh* mesh, std::ofstream& ofs, const std::string& indent);
private:

	bool FindMesh(FbxNode* node);
	bool SaveVertexData();
	void Shutdown();

	


private:
	FbxManager* manager;
	FbxImporter* importer;
	FbxScene* scene;
	FbxMesh* mesh;
	vert* vertices;
	size_t vertexCnt;
	std::string m_filename;
};