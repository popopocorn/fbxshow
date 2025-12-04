#include"fbxmanager.h"
#include <print>
#include <fstream>
bool MyFBXManager::Init()
{
	manager = FbxManager::Create();
	FbxIOSettings* ios = FbxIOSettings::Create(manager, IOSROOT);
	manager->SetIOSettings(ios);
	scene = FbxScene::Create(manager, "my scene");
	importer = FbxImporter::Create(manager, "");

	return true;
}

bool MyFBXManager::Load(const char* filename)
{
	bool retval;
    m_filename = filename;
	retval = importer->Initialize(filename, -1, manager->GetIOSettings());

	importer->Import(scene);
	importer->Destroy();
	
	FbxGeometryConverter converter(manager);
	converter.Triangulate(scene, true);

	retval = FindMesh(scene->GetRootNode());
	if (not retval) return false;

	SaveVertexData();;
	return true;

}

void MyFBXManager::print()
{
	if (vertices != nullptr)
	{
		for (int i = 0; i < vertexCnt; ++i) {
			std::print("x: {}, y:{}, z:{}\n", vertices[i].x ,vertices[i].y, vertices[i].z);
		}
	}
}

bool MyFBXManager::FindMesh(FbxNode* node)
{
	FbxNodeAttribute* att = node->GetNodeAttribute();
	if (nullptr != node->GetNodeAttribute()) 
	{
		if (node->GetNodeAttribute()->GetAttributeType() == FbxNodeAttribute::eMesh)
		{
			mesh = node->GetMesh();
			return true;
		}
	}
	int cnt = node->GetChildCount();
	for (int i = 0; i < cnt; ++i) 
	{
		if (true == FindMesh(node->GetChild(i)))
		{
			return true;
		}
	}

	return false;
}

bool MyFBXManager::SaveVertexData()
{
	vertexCnt = mesh->GetControlPointsCount();
	vertices = new vert[vertexCnt];
	FbxVector4* pos = mesh->GetControlPoints();
	if (not pos) return false;
	for (int i = 0; i < vertexCnt; ++i) {
		float x = float(pos[i][0]);
		float y = float(pos[i][2]);
		float z = float(pos[i][1]);
		vertices[i] = vert(x, y, z);

	}
	return true;
}

void MyFBXManager::Shutdown()
{
}

bool MyFBXManager::SaveAllToTxt()
{
    if (!scene) return false;

    // Load에서 읽은 파일 이름 기반으로 txt 생성
    std::string outFile = std::string(m_filename) + ".txt";
    std::ofstream ofs(outFile);
    if (!ofs.is_open()) return false;

    WriteNodeRecursive(scene->GetRootNode(), ofs, 0);

    ofs.close();
    return true;
}

void MyFBXManager::WriteNodeRecursive(FbxNode* node, std::ofstream& ofs, int depth)
{
    if (!node) return;

    std::string indent(depth * 2, ' ');
    ofs << indent << "Node: " << node->GetName() << "\n";

    int attrCount = node->GetNodeAttributeCount();
    for (int i = 0; i < attrCount; ++i)
    {
        FbxNodeAttribute* att = node->GetNodeAttributeByIndex(i);
        if (!att) continue;

        switch (att->GetAttributeType())
        {
        case FbxNodeAttribute::eMesh:
            ofs << indent << "  Mesh: " << att->GetName() << "\n";
            WriteMesh((FbxMesh*)att, ofs, indent + "    ");
            break;
        default:
            ofs << indent << "  Attribute: " << att->GetName() << "\n";
            break;
        }
    }

    int childCount = node->GetChildCount();
    for (int i = 0; i < childCount; ++i)
    {
        WriteNodeRecursive(node->GetChild(i), ofs, depth + 1);
    }
}

void MyFBXManager::WriteMesh(FbxMesh* mesh, std::ofstream& ofs, const std::string& indent)
{
    if (!mesh) return;

    int vertexCount = mesh->GetControlPointsCount();
    FbxVector4* controlPoints = mesh->GetControlPoints();

    ofs << indent << "VertexCount: " << vertexCount << "\n";
    for (int i = 0; i < vertexCount; ++i)
    {
        ofs << indent << "v[" << i << "]: "
            << controlPoints[i][0] << ", "
            << controlPoints[i][1] << ", "
            << controlPoints[i][2] << "\n";
    }

    int polygonCount = mesh->GetPolygonCount();
    ofs << indent << "PolygonCount: " << polygonCount << "\n";
    for (int i = 0; i < polygonCount; ++i)
    {
        int polySize = mesh->GetPolygonSize(i);
        ofs << indent << "p[" << i << "]: ";
        for (int j = 0; j < polySize; ++j)
        {
            int idx = mesh->GetPolygonVertex(i, j);
            ofs << idx << " ";
        }
        ofs << "\n";
    }

    int matCount = mesh->GetNode()->GetMaterialCount();
    for (int i = 0; i < matCount; ++i)
    {
        FbxSurfaceMaterial* mat = mesh->GetNode()->GetMaterial(i);
        if (mat) ofs << indent << "Material[" << i << "]: " << mat->GetName() << "\n";
    }
}
