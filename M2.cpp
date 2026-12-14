#include <bits/stdc++.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdio>
#include "rapidjson/document.h"
#include "rapidjson/filereadstream.h"
#include "rapidjson/filewritestream.h"
#include "rapidjson/prettywriter.h"
#include <vector>
#include <cmath>
#include <set>
#include <utility>

using namespace std;
using namespace rapidjson;

struct ShapeData
{
    int id;
    double sides;
    double stage_error;
    vector<vector<double>> areas;
};


auto findPolygon(vector<ShapeData> &allData)
{
    int n = allData.size();
    vector<vector<vector<double>>> hexagons(n + 1);

    for (const auto &p : allData)
    {
        int id = p.id;
        double a = p.sides;
        double e = p.stage_error;
        a = a-(2/sqrt(3))*e;
        double horiz_spacing = 1.5 * a;
        double vert_spacing = sqrt(3.0) * a;


        set<pair<int, int>> visited_cells;

        for (const auto &v : p.areas)
        {
            double x = v[0], y = v[1];
            double right = x + v[2];
            double bottom = y + v[3];

            int start_col = floor((x - a) / horiz_spacing);
            int end_col = ceil((right + a) / horiz_spacing);

            for (int col = start_col; col <= end_col; ++col)
            {
                double pcx = col * horiz_spacing;

                double y_offset = (abs(col) % 2 == 1) ? (vert_spacing / 2.0) : 0.0;

                int start_row = floor((y - y_offset - vert_spacing / 2.0) / vert_spacing);
                int end_row = ceil((bottom - y_offset + vert_spacing / 2.0) / vert_spacing);

                for (int row = start_row; row <= end_row; ++row)
                {
                    if (visited_cells.insert({col, row}).second)
                    {
                        double pcy = row * vert_spacing + y_offset;
                        hexagons[id].push_back({pcx, pcy});
                    }
                }
            }
        }
    }
    return hexagons;
}

// saving hexagons
void saveHexagonsToJson(const vector<vector<vector<double>>> &hexagons, const string &filename)
{
    Document doc;
    doc.SetArray();
    Document::AllocatorType &allocator = doc.GetAllocator();

    int flag = 1;
    for (const auto &hex : hexagons)
    {
        if (flag)
        {
            flag = 0;
            continue;
        }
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

    writer.SetMaxDecimalPlaces(6);

    doc.Accept(writer);
    fclose(fp);

    cout << "Successfully saved to " << filename << endl;
}

// main functions
int main()
{
    FILE *fp = fopen("Milestone2_input.json", "rb");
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

            if (item.HasMember("side") && item.HasMember("stage_error") && item["side"].IsNumber())
            {
                entry.sides = item["side"].GetDouble();
                entry.stage_error = item["stage_error"].GetDouble();
            }

            if (item.HasMember("care_areas")  && item["care_areas"].IsArray())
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

    auto hexagons = findPolygon(allData);

    saveHexagonsToJson(hexagons, "M2.json");

    return 0;
}
