/*
Copyright (c) 2013, Michael Kazhdan
All rights reserved.

Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

Redistributions of source code must retain the above copyright notice, this list of
conditions and the following disclaimer. Redistributions in binary form must reproduce
the above copyright notice, this list of conditions and the following disclaimer
in the documentation and/or other materials provided with the distribution. 

Neither the name of the Johns Hopkins University nor the names of its contributors
may be used to endorse or promote products derived from this software without specific
prior written permission. 

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY
EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO THE IMPLIED WARRANTIES 
OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT
SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED
TO, PROCUREMENT OF SUBSTITUTE  GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
DAMAGE.
*/
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#include "SignalProcessing/CubeGrid.h"
#include "SignalProcessing/Fourier.h"
#include "Util/Ply.h"
#include "Util/cmdLineParser.h"
#include "Util/Geometry.h"
#include "Util/Util.h"
#include "Util/Rasterizer.h"
#include "Util/EDT.h"
#include "Util/SphereSampler.h"
#include "Util/lineqn.h"
#include "Util/TriangleMesh.h"
#include "Util/SphericalPolynomials.h"
#include "Util/Signature.h"
#include <fbxsdk.h>
#include <fbxsdk/fileio/fbxiosettings.h>
#include <filesystem>
#include <iostream>
#include <Str/StrTool.h>
cmdLineString In( "in" ) , Out( "out" );
cmdLineInt Resolution( "res" , 64 ) , BandWidth( "bw" , 16 ) , Radii( "radii" , 32 ) , AnisotropicScale( "aScale" , 0 ) , Threads( "threads" , omp_get_num_procs() );
cmdLineFloat MomentRadiusScale( "radius" , 2.f ) , FallOff( "fallOff" , float(sqrt(8.)) );
cmdLineReadable NoCQ( "noCQ" ) , Double( "double" ) , Verbose( "verbose" ) , Binary( "binary" );

cmdLineReadable* params[] = { &In , &Out , &Resolution , &BandWidth , &Radii , &AnisotropicScale , &Threads , &MomentRadiusScale , &FallOff , &NoCQ , &Double , &Verbose , &Binary , NULL };
void MergeMesh(FbxNode* node, FbxMesh** newMesh, int vertexCountTotal);

enum ModelType
{
	FBX=0,
	PLY
};
ModelType modelType = FBX;

void ShowUsage( const char* ex )
{
	printf( "Usage %s:\n" , ex );
	printf( "\t --%s <input mesh>\n" , In.name );
	printf( "\t[--%s <output signature>]\n" , Out.name );
	printf( "\t[--%s <voxel resolution>=%d]\n" , Resolution.name , Resolution.value );
	printf( "\t[--%s <sph band-width>=%d]\n" , BandWidth.name , BandWidth.value );
	printf( "\t[--%s <sampling radii>=%d]\n" , Radii.name , Radii.value );
	printf( "\t[--%s <threads>=%d]\n" , Threads.name , Threads.value );
	printf( "\t[--%s <anisotropic scale>=%d]\n" , AnisotropicScale.name , AnisotropicScale.value );
	printf( "\t[--%s <moment radius scale>=%f]\n" , MomentRadiusScale.name , MomentRadiusScale.value );
	printf( "\t[--%s <Gaussian EDT fall off>=%f]\n" , FallOff.name , FallOff.value );
	printf( "\t[--%s]\n" , NoCQ.name );
	printf( "\t[--%s]\n" , Double.name );
	printf( "\t[--%s]\n" , Binary.name );
	printf( "\t[--%s]\n" , Verbose.name );
}


FbxVector4 multT(FbxNode* pNode, FbxVector4 vector)
{
	FbxAMatrix geoMatrix;
	geoMatrix.SetIdentity();
	if (pNode->GetNodeAttribute())
	{
		const FbxVector4 lT = pNode->GetGeometricTranslation(FbxNode::eSourcePivot);
		const FbxVector4 lR = pNode->GetGeometricRotation(FbxNode::eSourcePivot);
		const FbxVector4 lS = pNode->GetGeometricScaling(FbxNode::eSourcePivot);
		geoMatrix.SetTRS(lT, lR, lS);
	}
	/*FbxNode* pParentNode = pNode->GetParent();
	FbxAMatrix pParentMatrix;
	while (pParentNode != NULL)
	{
		pParentMatrix = pParentNode->EvaluateLocalTransform() * pParentMatrix;
		pParentNode = pParentNode->GetParent();
	}*/
	FbxAMatrix globalMatrix = pNode->EvaluateGlobalTransform();
	FbxAMatrix matrix = globalMatrix * geoMatrix;
	return matrix.MultT(vector);
}

void MergeMesh(FbxNode* node, FbxMesh** newMesh, int* vertexCountTotal)
{
	FbxMesh* mesh = node->GetMesh();
	node->EvaluateLocalTransform(FBXSDK_TIME_ZERO);
	if (mesh)
	{
		int vertexCount = mesh->GetControlPointsCount();
		int polyCount = 0;
		for (int i = 0; i < vertexCount; ++i) 
		{
			int newIndex = i + (*vertexCountTotal);
			
				
			(*newMesh)->SetControlPointAt(multT(node, mesh->GetControlPointAt(i)), newIndex);
		}
		for (int i = 0; i < mesh->GetPolygonCount(); ++i)
		{
			int v1 = mesh->GetPolygonVertex(i, 0);
			int v2 = mesh->GetPolygonVertex(i, 1);
			int v3 = mesh->GetPolygonVertex(i, 2);

			(*newMesh)->BeginPolygon();

			(*newMesh)->AddPolygon(v1 + (*vertexCountTotal));
			(*newMesh)->AddPolygon(v2 + (*vertexCountTotal));
			(*newMesh)->AddPolygon(v3 + (*vertexCountTotal));

			(*newMesh)->EndPolygon();
		}

		(*vertexCountTotal) += vertexCount;
	}
	int childCount = node->GetChildCount();
	for (int i=0; i< childCount; i++)
	{
		MergeMesh(node->GetChild(i), newMesh, vertexCountTotal);
	}
	
}

std::string getFileName(const std::string& filePath) {
	size_t pos = filePath.find_last_of("/\\");
	if (pos == std::string::npos) {
		return filePath;
	}
	return filePath.substr(pos + 1);
}

template< class Real >
void FbxReadTriangles(
	const char* filePath,
	std::vector< Point3D< Real > >& vertices,
	std::vector< TriangleIndex >& triangles)
{
	// Create the FBX SDK manager
	FbxManager* lSdkManager = FbxManager::Create();

	// Create an IOSettings object.
	FbxIOSettings* ios = FbxIOSettings::Create(lSdkManager, IOSROOT);
	lSdkManager->SetIOSettings(ios);

	// Create an importer.
	FbxImporter* lImporter = FbxImporter::Create(lSdkManager, "");

	// Initialize the importer.
	bool lImportStatus = lImporter->Initialize(filePath, -1, lSdkManager->GetIOSettings());
	if (!lImportStatus) 
	{
		
		printf("Call to FbxImporter::Initialize() failed.%s\n", filePath);
		printf("Error returned: %s\n\n", lImporter->GetStatus().GetErrorString());
		return;
	}
	// Create a new scene so it can be populated by the imported file.
	FbxScene* fbxScene = FbxScene::Create(lSdkManager, "myScene");

	// Import the contents of the file into the scene.
	lImporter->Import(fbxScene);

	//将多边形三角面化
	FbxGeometryConverter clsConverter(lSdkManager);
	bool status = clsConverter.Triangulate(fbxScene, true);
	if (!status)
	{
		std::cout << "FbxGeometryConverter::Triangulate error" << std::endl;
		return;
	}
	//mesh合并
	FbxNode* myroot = nullptr;
	myroot = fbxScene->GetRootNode();
	int childCount = myroot->GetChildCount();
	FbxMesh* resultMesh = FbxMesh::Create(lSdkManager, "");
	for (int childNum=0; childNum < childCount; ++childNum)
	{
		int totalCount = resultMesh->GetControlPointsCount();
		MergeMesh(myroot->GetChild(childNum), &resultMesh, &totalCount);
	}
	while (myroot->GetChildCount()>0)
	{
		myroot->RemoveChild(myroot->GetChild(0));
	}
	FbxNode* lNode = FbxNode::Create(fbxScene, "");
	lNode->SetNodeAttribute(resultMesh);
	myroot->AddChild(lNode);
	//获取顶点和索引
	//FbxMesh* mesh = lNode->GetMesh();
	//if (mesh)
	FbxMesh* mesh = resultMesh;
	{
		int loop = mesh->GetControlPointsCount();
		for (int pointNum = 0; pointNum < loop; ++pointNum)
		{
			FbxVector4 point = mesh->GetControlPointAt(pointNum);
			Point3D< Real > point3d(point[0], point[1], point[2]);
			vertices.push_back(point3d);
		}
		//获取顶点索引
		std::vector<int> indexs;
		for (int i = 0; i < mesh->GetPolygonCount(); ++i)
		{
			if (mesh->GetPolygonSize(i) == 3)
			{

				int v1 = mesh->GetPolygonVertex(i, 0);
				int v2 = mesh->GetPolygonVertex(i, 1);
				int v3 = mesh->GetPolygonVertex(i, 2);
				TriangleIndex tIndex(v1, v2, v3);
				triangles.push_back(tIndex);
			}
		}
	}

	// Create an exporter.  用来调试看看合并后的模型是否正确
	/*std::string temp(filePath);
	std::string outName = getFileName(temp);
	FbxExporter* lExporter = FbxExporter::Create(lSdkManager, "");
	std::string mergeOut("D:/Data/model/Test/1/out/");
	mergeOut += outName;
	bool lExportStatus = lExporter->Initialize(mergeOut.c_str(), -1, lSdkManager->GetIOSettings());
	lExporter->Export(fbxScene);
	lExporter->Destroy();*/

	lImporter->Destroy();
}

template< class Real >
int run( void )
{
	std::vector< Point3D< Real > > vertices;
	std::vector< TriangleIndex > triangles;
	// Read in the mesh
	{
		if (modelType == FBX)
		{
			
			if (LuTool::StrTool::ContainsChinese(In.value))
			{
				char* newStr = NULL;
				FbxAnsiToUTF8(In.value, newStr);// Fbx Sdk 提供的字符编码转换API
				if (NULL != newStr)
				{
					FbxReadTriangles(newStr, vertices, triangles);
					delete[] newStr;
				}
			}
			else
			{
				FbxReadTriangles(In.value, vertices, triangles);
			}

		}
		else if (modelType == PLY)
		{
			int fileType;
			std::vector< PlyColorVertex< float > > _vertices;
			PlyReadTriangles( In.value , _vertices , triangles , PlyColorVertex< float >::ReadProperties , NULL , PlyColorVertex< float >::ReadComponents , fileType );
			vertices.resize( _vertices.size() );
			for( int i=0 ; i<vertices.size() ; i++ ) vertices[i] = Point3D< Real >( _vertices[i].point );
		}
		else
		{
			fprintf(stderr, "This model is not supported: %s", In.value);
			return -1;
		}

		SquareMatrix< Real , 4 > xForm = GetAligningXForm( vertices , triangles , Real(MomentRadiusScale.value) , AnisotropicScale.value );
		XForm( vertices , xForm , Threads.value );
	}
	// Normalize translation and scale
#pragma omp parallel for num_threads( Threads.value )
	for( int i=0 ; i<vertices.size() ; i++ ) vertices[i] = vertices[i] * Real(0.5) + Point3D< Real >( Real(0.5) , Real(0.5) , Real(0.5) );

	CubeGrid< char > grid;
	CubeGrid< Real > gedt;
	std::vector< FourierKeyS2< Real > > sKeys;
	double t;

	// Compute the rasterization
	t = Time();
	{
		grid.resize( Resolution.value );
		Rasterize( vertices , triangles , grid , Real(1.5) , Threads.value );
	}
	if( Verbose.set ) printf( "\tRasterization time: %.2f(s)\n" , Time()-t );

	// Compute the Gaussian EDT
	t = Time();
	{
		GaussianEDT( grid , gedt , Real(FallOff.value) , Threads.value );
	}
	if( Verbose.set ) printf( "\tGaussian EDT time: %.2f(s)\n" , Time()-t );

	// Compute the spherical harmonic decomposition of the concentric spheres (weighted by radius)
	t = Time();
	{
		Real radius = Real(Resolution.value)/2;
		Point3D< Real > center = Point3D< Real >( radius , radius , radius );
		SampleSpheres( gedt , sKeys , center , radius , Radii.value , Resolution.value , Threads.value );
		
		Real norm = 0;
		for( int i=0 ; i<sKeys.size() ; i++ ) norm += sKeys[i].squareNorm();
		norm = Real( sqrt(norm) );
		for( int i=0 ; i<sKeys.size() ; i++ ) sKeys[i] /= norm;
	}
	if( Verbose.set ) printf( "\tSpherical Harmonic time: %.2f(s)\n" , Time()-t );

	// Compute the signature
	if( Out.set )
	{
		int bw = BandWidth.value;
		Signature< Real > sig( !NoCQ.set ? (bw+1) * int( sKeys.size() ) : bw * int( sKeys.size() ) );
		for( int i=0 ; i<sKeys.size() ; i++ )
			if( !NoCQ.set )
			{
				int idx = 0;
				Point3D< Real > cq = ConstantAndQuadratic( sKeys[i] );
				for( int j=0 ; j<3 ; j++ ) sig[i*(bw+1)+idx ] = cq[j] , idx++;
				for( int b=0 ; b<bw ; b++ ) if( b!=0 && b!=2 )
				{
					Real _norm2 = sKeys[i](b,0).squareNorm();
					for( int j=1 ; j<=b ; j++ ) _norm2 += sKeys[i](b,j).squareNorm()*2;
					sig[i*(bw+1)+idx] = Real( sqrt(_norm2) );
					idx++;
				}
			}
			else
			{
				for( int b=0 ; b<bw ; b++ )
				{
					Real _norm2 = sKeys[i](b,0).squareNorm();
					for( int j=1 ; j<=b ; j++ ) _norm2 += sKeys[i](b,j).squareNorm()*2;
					sig[i*bw+b] = Real( sqrt(_norm2) );
				}
			}
		sig.write( Out.value , Binary.set );
	}
	return EXIT_SUCCESS;
}


int MultipleFile(int argc, char* argv[], std::string folder)
{
	std::string extension = ".fbx";  // 要搜索的文件后缀
	try {
		for (const auto& entry : std::filesystem::directory_iterator(folder))
		{
			if (entry.is_regular_file() && entry.path().extension() == extension)
			{
				std::cout << entry.path() << std::endl;

				

			}
		}
		 
	}
	catch (const std::filesystem::filesystem_error& e)
	{
		std::cerr << e.what() << std::endl;
	}
	return 0; 
}

int Single()
{
	printf("%s file running\n", In.value);
	std::string filePath(In.value);
	size_t pos = filePath.rfind('.');
	std::string suffix = "";
	if (pos != std::string::npos)
	{
		suffix = filePath.substr(pos + 1);
	}
	if (suffix == "fbx" || suffix == "FBX")
	{
		modelType = FBX;
	}
	else if (suffix == "ply" || suffix == "PLY")
	{
		modelType = PLY;
	}
	else
	{
		fprintf(stderr, "This model is not supported: %s", In.value);
		return -1;
	}
	int ret;
	double t = Time();
	if (Double.set) ret = run< double >();
	else             ret = run< float  >();
	if (Verbose.set) printf("Total Time: %.2f(s)\n", Time() - t);
	return ret;
}

int main(int argc, char* argv[])
{
	cmdLineParse(argc, argv, params, std::vector< std::string >());
	if (!In.set)
	{
		ShowUsage(argv[0]);
		return EXIT_FAILURE;
	}
	if (BandWidth.value > Resolution.value / 2)
	{
		fprintf(stderr, "[WARNING] Resetting band-width: %d -> %d\n", BandWidth.value, Resolution.value / 2);
		BandWidth.value = Resolution.value / 2;
	}

	std::string inValueGB = LuTool::StrTool::TryConvertToGb2312(In.value);
	std::string outValueGB = LuTool::StrTool::TryConvertToGb2312(Out.value);

	if (!std::filesystem::exists(inValueGB))
	{
		std::cout << In.value << "not found" << std::endl;
		return -1;
	}
	
	if (std::filesystem::is_directory(inValueGB))
	{
		std::string myfolder = inValueGB;
		std::string myoutFolder = outValueGB;
		std::string extension = ".fbx";  // 要搜索的文件后缀
		try {
			for (const auto& entry : std::filesystem::directory_iterator(myfolder))
			{
				if (entry.is_regular_file() && entry.path().extension() == extension)
				{
					std::string targeFilePath = entry.path().string();
					std::string targeFileName = entry.path().filename().string();
#ifdef WIN32
					In.value = _strdup(targeFilePath.c_str());
#else // !WIN32
					In.value = strdup(targeFilePath.c_str());
#endif // WIN32

					std::string outFolder = myoutFolder;
					outFolder.append("/");
					outFolder.append(targeFileName);
					outFolder.append(".sd");
#ifdef WIN32
					Out.value = _strdup(outFolder.c_str());
#else // !WIN32
					Out.value = strdup(outFolder.c_str());
#endif // WIN32
					Single();
				}
			}

		}
		catch (const std::filesystem::filesystem_error& e)
		{
			std::cerr << e.what() << std::endl;
		}
		return 0;
	}
	else
	{
#ifdef WIN32
		In.value = _strdup(inValueGB.c_str());
#else // !WIN32
		In.value = strdup(inValueGB.c_str());
#endif // WIN32

#ifdef WIN32
		Out.value = _strdup(outValueGB.c_str());
#else // !WIN32
		Out.value = strdup(outValueGB.c_str());
#endif // WIN32
		return Single();
	}



	/*size_t pos = filePath.rfind('.');
	std::string suffix = "";
	if (pos != std::string::npos)
	{
		suffix = filePath.substr(pos + 1);
	}
	if (suffix == "fbx" || suffix == "FBX")
	{
		modelType = FBX;
	}
	else if (suffix == "ply" || suffix == "PLY")
	{
		modelType = PLY;
	}
	else
	{
		fprintf(stderr, "This model is not supported: %s", In.value);
		return -1;
	}
	int ret;
	double t = Time();
	if (Double.set) ret = run< double >();
	else             ret = run< float  >();
	if (Verbose.set) printf("Total Time: %.2f(s)\n", Time() - t);
	return ret;*/
}