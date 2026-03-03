#include "GraphEnumerator.h"
#include "Graphviz.h"

#include "ranking.h"

#include <cassert>
#include <chrono>
#include <filesystem>
#include <format>
#include <numeric>
#include <iostream>

struct Options
{
    EnumerationOptions enumeration;

    struct Graphviz
    {
        bool write;
        bool call;
    }
    graphviz;

    bool printCompleteness;

    Options()
    {
        enumeration = {
            .skipDisconnected = false,
            .skipLoops = false,
            .skipMultiedges = false
        };

        graphviz = {
            .write = true,
            .call = false
        };

        printCompleteness = true;
    }
};

// https://stackoverflow.com/questions/865668/parsing-command-line-arguments-in-c/868894#868894
class InputParser
{
public:
    InputParser(int argc, char** argv)
    {
        for (int i = 1; i < argc; ++i)
        {
            tokens.emplace_back(argv[i]);
        }
    }
    /// @author iain
    const std::string& getCmdOption(const std::string& option) const
    {
        auto itr = std::ranges::find(tokens, option);
        if (itr != tokens.cend() && ++itr != tokens.cend())
        {
            return *itr;
        }
        static const std::string emptyString = "";
        return emptyString;
    }
    /// @author iain
    bool cmdOptionExists(const std::string& option) const
    {
        return std::ranges::find(tokens, option) != tokens.cend();
    }
private:
    std::vector<std::string> tokens;
};

void processGraphGrouppoid(const VerticesNum& vertNum, const Options& options);

std::tuple<VerticesNum, Options> parseCmd(int argc, char** argv);

int main(int argc, char** argv)
try
{
    /* // Some usage of classes examples
    Index n = 3;
    Permutation perm(n);
    std::ranges::iota(perm, 0);
    do
    {
        std::cout << std::format("{}", perm) << " - " << permNum(perm) << "\n";
    }
    while (std::ranges::next_permutation(perm).found);

    std::cout << "\n";
    Matching m(3);
    do
    {
        vector<int> p(m.perm.size());
        for (int i = 0; i < p.size(); ++i)
            p[i] = m.perm[i] + 1;
        std::cout << m.perm << " - " << get_number_of_equivalence_class(p) << '\n';
    }
    while (m.next());

    return 0;*/
    

    if (argc < 2)
    {
        std::cout << "Usage example:\n";
        std::cout << argv[0] << " -v \"0 3 0 1\" -s dlm -g wc -c\n";

        return -1;
    }

    const auto [vertNum, options] = parseCmd(argc, argv);

    namespace ch = std::chrono;
    const auto begin = ch::steady_clock::now();

    processGraphGrouppoid(vertNum, options);

    const auto end = ch::steady_clock::now();
    std::cout << "\nComplete in " << ch::duration_cast<ch::milliseconds>(end - begin).count() << " [ms]" << std::endl;

    return 0;
}
catch (std::invalid_argument& e)
{
    std::cerr << e.what() << std::endl;
    return -1;
}
catch (std::exception& e)
{
    std::cerr << "\nProgram aborted due to an unhandled exception: " << e.what() << std::endl;
    return -3;
}
catch (...)
{
    std::cerr << "\nProgram aborted due to an unhandled exception." << std::endl;
    return -4;
};

VerticesNum parseValencyData(const std::string& str)
{
    VerticesNum vertNums;

    std::stringstream ss{ str };
    while (!ss.eof())
    {
        std::string tmp;
        ss >> tmp;

        int num;
        if (std::stringstream{ tmp } >> num)
        {
            //if (not std::in_range<Index>(num))
            if (not (0 <= num && num <= std::numeric_limits<Index>::max()))
            {
                throw std::invalid_argument("Invalid vertex valency: " + std::to_string(num));
            }
            vertNums.push_back(static_cast<Index>(num));
        }
    }

    return vertNums;
}
bool hasSymbol(const std::string& str, char c)
{
    return std::find(str.cbegin(), str.cend(), c) != str.cend();
}
Options parseOptions(const InputParser& input)
{
    Options options;

    std::string str;

    str = input.getCmdOption("-s");
    if (not str.empty())
    {
        options.enumeration.skipDisconnected = hasSymbol(str, 'd');
        options.enumeration.skipLoops        = hasSymbol(str, 'l');
        options.enumeration.skipMultiedges   = hasSymbol(str, 'm');
    }

    str = input.getCmdOption("-g");
    if (not str.empty())
    {
        options.graphviz.write = hasSymbol(str, 'w');
        options.graphviz.call  = hasSymbol(str, 'c');
    }

    options.printCompleteness = input.cmdOptionExists("-c");

    return options;
}
std::tuple<VerticesNum, Options> parseCmd(int argc, char** argv)
{
    const InputParser input(argc, argv);

    const std::string vertNumStr = input.cmdOptionExists("-v") ? input.getCmdOption("-v") : argv[1];
    const VerticesNum vertNum = parseValencyData(vertNumStr);

    const Options options = parseOptions(input);

    return { vertNum, options };
}

void printValencyData(const VerticesNum& vertNum)
{
    std::vector<Index> vals(vertNum.size());
    std::ranges::iota(vals, static_cast<Index>(0));

    std::cout << "Valences: " << vals << '\n';
    std::cout << "Vert cnt: " << vertNum << '\n';
}

std::string getSkipString(const EnumerationOptions& enumOptions)
{
    std::string str = "";
    if (enumOptions.skipDisconnected || enumOptions.skipLoops || enumOptions.skipMultiedges)
    {
        str += " without ";

        std::string separator = "";
        const auto addWordIf = [&](bool condition, const std::string& word) -> void
            {
                if (condition)
                {
                    str += separator + word;
                    separator = ", ";
                }
            };

        addWordIf(enumOptions.skipDisconnected, "disconnected");
        addWordIf(enumOptions.skipLoops, "loops");
        addWordIf(enumOptions.skipMultiedges, "multi-edges");
    }

    return str;
}
void createAndChangeCurrentDir(const VerticesNum& vertNum, const EnumerationOptions& enumOptions)
{
    const auto vertNumStr = std::format("{}", vertNum);
    const auto dirName = vertNumStr + getSkipString(enumOptions);

    namespace fs = std::filesystem;
    fs::create_directory(dirName);
    fs::current_path(fs::current_path() / dirName);
}

void processGraphGrouppoid(const VerticesNum& vertNum, const Options& options)
{
    printValencyData(vertNum);

    const GraphsData graphsData{ vertNum };
    GraphEnumerator g{ graphsData, options.enumeration };

    std::cout << "Vert sym group order = " << graphsData.vertexSymmetryGroupOrder() << '\n' << std::endl;

    if (options.graphviz.write)
    {
        createAndChangeCurrentDir(vertNum, options.enumeration);
    }

    Number isomClassCount = 0;
    while (g.next())
    {
        std::cout << "New isom class: " << g.matching.perm << std::endl;
        std::cout << "Automorphism group order = " << g.autGroupOrder << std::endl;

        if (options.graphviz.write)
        {
            writeGraphviz(graphsData, g.matching.perm, g.autGroupOrder);
        }

        ++isomClassCount;

        if (options.printCompleteness)
        {
            const double complete = static_cast<double>(g.matchingIndex) / g.matching.matchingsCount;
            std::cout << complete * 100 << "% complete" << std::endl;
        }
    }
    if (options.printCompleteness)
    {
        std::cout << "100% complete\n";
    }

    std::cout << "\nNumber of isomorphism classes = " << isomClassCount << std::endl;

    if (options.graphviz.write && options.graphviz.call)
    {
        callGraphviz();
    }
}