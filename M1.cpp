#include<bits/stdc++.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdio>
#include "rapidjson/document.h"
#include "rapidjson/filereadstream.h"
#include "rapidjson/filewritestream.h" 
#include "rapidjson/prettywriter.h"

using namespace std;
using namespace rapidjson;

struct ShapeData
{
    int id;                       
    double sides;                 
    vector<vector<double>> areas;
};

//finding all the polygons center's
auto findPolygon(vector<ShapeData>& allData)
{
    int n = allData.size();
    vector<vector<vector<double>>> hexagons(n);

    for(auto p : allData)
    {
        int id = p.id;
        double a = p.sides;

        for(auto &v : p.areas)
        {
            double x = v[0], y = v[1];
            
            double w = x + v[2], h = y + v[3];

            double pcx = x + a/2.0;
            double pcy = y + (sqrt(3)*a)/2.0;
            
            int count = 0;
            while(pcx + (a*sqrt(3)) / 2.0 < w)
            {
                count++;

                while (pcy + (a*sqrt(3)) / 2.0 < h)
                {
                    pcy = pcy + sqrt(3)*a;
                    hexagons[id].push_back({pcx, pcy});
                }

                pcx = pcx + sqrt(3)*a;
                
                if(count%2 == 1) pcy = 0;
                else pcy = (sqrt(3)*a)/2.0;
            }
            
        }
    }

    return hexagons;
}

//saving hexagons
void saveHexagonsToJson(const vector<vector<vector<double>>> &hexagons, const string &filename)
{
    Document doc;
    doc.SetArray();
    Document::AllocatorType &allocator = doc.GetAllocator();

    for (const auto &hex : hexagons)
    {
        Value hexArray(kArrayType);

        for (const auto &point : hex)
        {
            Value pointArray(kArrayType);

            for (double coord : point)
            {
                pointArray.PushBack(coord, allocator);
            }
            hexArray.PushBack(pointArray, allocator);
        }
        doc.PushBack(hexArray, allocator);
    }

    FILE *fp = fopen(filename.c_str(), "wb");
    if (!fp)
    {
        cerr << "Error: Could not open file for writing." << endl;
        return;
    }

    char writeBuffer[65536];
    FileWriteStream os(fp, writeBuffer, sizeof(writeBuffer));

    PrettyWriter<FileWriteStream> writer(os); 
    doc.Accept(writer);

    fclose(fp);
    cout << "Successfully saved to " << filename << endl;
}

// main functions
int main()
{
    FILE *fp = fopen("Milestone1_input.json", "rb");
    if (!fp)
    {
        cerr << "Failed to open file." << endl;
        return 1;
    }

    char readBuffer[65536];
    FileReadStream is(fp, readBuffer, sizeof(readBuffer));

    Document d;
    d.ParseStream(is);
    fclose(fp);

    if (d.HasParseError() || !d.IsArray())
    {
        cerr << "JSON parse error or root is not an array." << endl;
        return 1;
    }

    vector<ShapeData> allData;
    int uniqueIdCounter = 1;

    // Loop through the root JSON array
    for (SizeType i = 0; i < d.Size(); i++)
    {
        const Value &item = d[i];

        if (item.IsObject())
        {
            ShapeData entry;
            entry.id = uniqueIdCounter++;

            if (item.HasMember("side") && item["side"].IsNumber())
            {
                entry.sides = item["side"].GetDouble();
            }

            if (item.HasMember("care_areas") && item["care_areas"].IsArray())
            {
                const Value &outerArray = item["care_areas"];

                for (SizeType j = 0; j < outerArray.Size(); j++)
                {
                    if (outerArray[j].IsArray())
                    {
                        vector<double> innerVec;
                        const Value &innerArray = outerArray[j];

                        for (SizeType k = 0; k < innerArray.Size(); k++)
                        {
                            if (innerArray[k].IsNumber())
                            {
                                innerVec.push_back(innerArray[k].GetDouble());
                            }
                        }
                        entry.areas.push_back(innerVec);
                    }
                }
            }

            allData.push_back(entry);
        }
    }

    // for (const auto &data : allData)
    // {
    //     cout << "ID: " << data.id << " | Sides: " << data.sides << "\n";
    //     cout << "Areas: ";
    //     for (const auto &row : data.areas)
    //     {
    //         cout << "[ ";
    //         for (double val : row)
    //         {
    //             cout << val << " ";
    //         }
    //         cout << "] ";
    //     }
    //     cout << "\n-------------------\n";
    // }

    auto hexagons = findPolygon(allData);

    // saveHexagonsToJson(hexagons, "hexagons.json");

    return 0;
}
