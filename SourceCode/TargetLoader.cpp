#include "TargetLoader.h"
#include"../Engine/CsvReader.h"

using namespace DirectX;

TargetLoader::TargetLoader()
{}

TargetLoader::~TargetLoader()
{}

std::vector<DirectX::XMFLOAT3> TargetLoader::Load(std::string filename)
{
    CsvReader csv;
    csv.Load(filename);
    int width = csv.GetWidth();
    int height = csv.GetHeight();

    std::vector<XMFLOAT3> list;
    list.clear();
    //もしCSVの幅がデータの要素数と合っていなければ抜ける
    if (width != 3)return list;

    for (int y = 0; y < height; y++)
    {
        //コメントだったら抜ける
        char str = csv.GetString(0, y).front();
        if (str == '#')continue;
        if (str == '/')continue;

        XMFLOAT3 pos;
        pos.x = csv.GetFloatValue(0, y);
        pos.y = csv.GetFloatValue(1, y);
        pos.z = csv.GetFloatValue(2, y);

        list.push_back(pos);
    }

    return list;
}
