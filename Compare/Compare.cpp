#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <filesystem>

enum CompareType
{
    EuclidDis = 0,//欧几里得距离
    ManhattanDis, //曼哈顿距离
    CosineSim     //余弦相似度
};
CompareType compareType;
void _split(const std::string& s, char delim, std::vector<std::string>& elems) 
{
    std::stringstream ss(s);
    std::string item;

    while (std::getline(ss, item, delim)) 
    {
        elems.push_back(item);
    }
}
std::vector<std::string> split(const std::string& s, char delim) 
{
    std::vector<std::string> elems;
    _split(s, delim, elems);
    return elems;
}

float CompareFile(std::string& targetFilePath, std::string& compareFilePath)
{
    std::ifstream targetFile(targetFilePath);
    std::string targetContent;
    std::getline(targetFile, targetContent);
    std::getline(targetFile, targetContent);
    targetFile.close();
    std::vector<std::string> targetContentVec = split(targetContent, ' ');

    std::ifstream compareFile(compareFilePath);
    std::string compareContent;
    std::getline(compareFile, compareContent);
    std::getline(compareFile, compareContent);
    compareFile.close();
    std::vector<std::string> compareContentVec = split(compareContent, ' ');

    float result = 0;
    if (compareType == EuclidDis)
    {
        for (int i = 1; i < targetContentVec.size(); ++i)
        {
            float js = std::stof(targetContentVec[i]) - std::stof(compareContentVec[i]);
            js = pow(js, 2);
            result += js;
        }
        result = pow(result, 0.5);
        result = 1.0f - result;
    }
    else if (compareType == ManhattanDis)
    {
        for (int i = 1; i < targetContentVec.size(); ++i)
        {
            float js =std::abs(std::stof(targetContentVec[i]) - std::stof(compareContentVec[i]));
            result += js;
        }
    }
    else if (compareType == CosineSim)
    {
        float fz = 0;
        float fm1 = 0;
        float fm2 = 0;
        for (int i = 1; i < targetContentVec.size(); ++i)
        {
            float a = std::stof(targetContentVec[i]);
            float b = std::stof(compareContentVec[i]);
            float c = a * b;
            fz += c;

            fm1 += pow(a, 2);
            fm2 += pow(b, 2);
        }
        result = fz / (pow(fm1, 0.5) * pow(fm2, 0.5));
    }
    
    return result;
}

std::string GetSuffix(std::string& filePath)
{
    std::replace(filePath.begin(), filePath.end(), '\\', '/');
    size_t pos = filePath.rfind('/');
    std::string suffix = "";
    if (pos != std::string::npos)
    {
        suffix = filePath.substr(pos + 1);
    }
    return suffix;
}

int main(int argc, char* argv[]) 
{
    if (argc!=7)
    {
        std::cout << "Incorrect input parameters" << std::endl;
        return -1;
    }
    std::string targetFile = "";
    std::string compareFile = "";
    std::string compareFolder = "";
    for (int i = 1; i < argc; ++i) 
    {
        std::string argcStr(argv[i]);
        if (argcStr=="-t")
        {
            targetFile = std::string(argv[++i]);
        }
        else if (argcStr == "-c")
        {
            compareFile = std::string(argv[++i]);
        }
        else if (argcStr == "-f")
        {
            compareFolder = std::string(argv[++i]);
        }
        else if (argcStr == "-ct")
        {
            compareType = CompareType(std::stoi(argv[++i]));
        }
    }
    std::string outContent = "";
    if (compareFile.size()>1)
    {
        float result = CompareFile(targetFile, compareFile);
        outContent.append(GetSuffix(targetFile));
        outContent.append(" & ");
        outContent.append(GetSuffix(compareFile));
        outContent.append(" : ");
        outContent.append(std::to_string(result));
        outContent.append("\n");
        std::cout << outContent << std::endl;
    }
    else if (compareFolder.size()>1)
    {
        std::string extension = ".sd";  // 要搜索的文件后缀
        try {
            for (const auto& entry : std::filesystem::directory_iterator(compareFolder))
            {
                if (entry.is_regular_file() && entry.path().extension() == extension) 
                {
                    std::cout << entry.path() << std::endl;
                   
                    compareFile = entry.path().string();
                    float result = CompareFile(targetFile, compareFile);
                    outContent.append(GetSuffix(targetFile));
                    outContent.append(" & ");
                    outContent.append(GetSuffix(compareFile));
                    outContent.append(" : ");
                    outContent.append(std::to_string(result));
                    outContent.append("\n");
                    
                }
            }
            std::cout << outContent << std::endl;
        }
        catch (const std::filesystem::filesystem_error& e) 
        {
            std::cerr << e.what() << std::endl;
        }
    }


    std::ofstream file("shResult.txt", std::ios::out); // 创建ofstream对象，打开文件
    if (!file.is_open()) 
    {
        std::cerr << "无法打开文件" << std::endl;
        return -1;
    }

    file << outContent << std::endl; // 向文件写入一行数据
    file.close(); // 关闭文件
    return 0;
}