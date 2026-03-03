#include "Graphviz.h"

#include <filesystem>
#include <format>
#include <fstream>

std::string makeFileName(const Permutation& matching, Number autGroupOrder = 0)
{
    std::string fileName = std::format("{}", matching);
    if (autGroupOrder != 0)
    {
        fileName += std::format(" aut = {}", autGroupOrder);
    }
    fileName += ".dot";

    return fileName;
}
void writeGraphviz(const GraphsData& graphsData, const Permutation& matching, Number autGroupOrder)
{
    std::ofstream fout(makeFileName(matching, autGroupOrder));

    fout << "graph {\n";

    for (Index vertIndex = 0; vertIndex < graphsData.vertexCount; ++vertIndex)
    {
        fout << '\t' << +vertIndex << " [shape=point]\n";
    }

    for (Index edgeNum = 0; edgeNum < graphsData.edgesCount; ++edgeNum)
    {
        const auto edgeVertices = graphsData.getEdgeVertices(matching, edgeNum);
        fout << '\t' << +edgeVertices.first << " -- " << +edgeVertices.second << '\n';
    }

    fout << "}";
}

void callGraphviz()
{
    std::cout << "\nTell the graphviz to draw graphs we generated" << std::endl;

    namespace fs = std::filesystem;
    for (const auto& entry : fs::directory_iterator(fs::current_path()))
    {
        auto filename = entry.path().filename();
        if (entry.is_regular_file() && filename.extension() == ".dot")
        {
            std::stringstream cmd;
            cmd << "dot -Tsvg " << filename;
            filename.replace_extension("svg");
            cmd << " > " << filename;

            std::cout << cmd.str() << std::endl;
            const auto graphvizRet = system(cmd.str().c_str());
            if (graphvizRet != 0)
            {
                std::cerr << "Graphviz returned " << graphvizRet << std::endl;
            }
        }
    }
}