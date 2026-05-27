#ifndef FBXFILE_INCLUDED
#define FBXFILE_INCLUDED

#include <vector>
#include "Geometry.h"
#include <fbxsdk.h>
#include <fbxsdk/fileio/fbxiosettings.h>

template< class Real >
void ReadFbxFile(
	char* filePath,
	std::vector< Point3D< Real > >& vertices,
	std::vector< TriangleIndex >& triangles);

template< class Real >
void ReadFbxFile(
	char* filePath,
	std::vector< Point3D< Real > >& vertices,
	std::vector< TriangleIndex >& triangles)
{
	// Create the FBX SDK manager
	FbxManager* lSdkManager = FbxManager::Create();

	// Create an IOSettings object.
	FbxIOSettings* ios = FbxIOSettings::Create(lSdkManager, IOSROOT);
	lSdkManager->SetIOSettings(ios);

	// ... Configure the FbxIOSettings object ...

	// Create an importer.
	FbxImporter* lImporter = FbxImporter::Create(lSdkManager, "");

	// Declare the path and filename of the file containing the scene.
	// In this case, we are assuming the file is in the same directory as the executable.
	//const char* lFilename = "D:/test/11/desk/desk7.fbx";

	// Initialize the importer.
	bool lImportStatus = lImporter->Initialize(filePath, -1, lSdkManager->GetIOSettings());
	if (!lImportStatus) {
		printf("Call to FbxImporter::Initialize() failed.\n");
		printf("Error returned: %s\n\n", lImporter->GetStatus().GetErrorString());
		return;
	}
	// Create a new scene so it can be populated by the imported file.
	FbxScene* fbxScene = FbxScene::Create(lSdkManager, "myScene");

	// Import the contents of the file into the scene.
	lImporter->Import(fbxScene);
	


    // 创建一个FbxNode属性的迭代器
    FbxNode* root = fbxScene->GetRootNode();
    FbxMesh* mesh = root->GetMesh();

    if (mesh) {
      
        // 遍历所有的 polygon (三角形)
        for (int poly = 0; poly < mesh->GetPolygonCount(); ++poly) {
            // 获取每个多边形的顶点数
            int controlPointIndexCount = mesh->GetPolygonSize(poly);

            // 遍历多边形的每个顶点
			TriangleIndex triIndex;
            for (int vert = 0; vert < controlPointIndexCount; ++vert) {
                // 获取控制点的索引
                int controlPointIndex = mesh->GetPolygonVertex(poly, vert);

                // 获取顶点位置
                FbxVector4 position = mesh->GetControlPointAt(controlPointIndex);
				
				Point3D< Real > point3d(position(0), position(1), position(2));
				vertices.push_back(point3d);
				triIndex[vert] = controlPointIndex;
            }
			triangles.push_back(triIndex);
        }
    }

	lImporter->Destroy();
}

#endif