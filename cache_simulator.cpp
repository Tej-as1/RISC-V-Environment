#include "cache_simulator.h"
#include "replacement_policy.h"
#include <iomanip>
using namespace std;

cache::cache(cache &&) noexcept = default;
cache &cache::operator=(cache &&) noexcept = default;
cache::~cache() = default;

unique_ptr<cache> enableCache(const string &file_name)
{
    ifstream file(file_name);
    string line;
    int i = 1;
    int cache_size;
    int block_size;
    int associativity;
    string write_back_policy;
    string replacement_policy;
    while (getline(file, line))
    {
        switch (i)
        {
        case 1:
            cache_size = stoi(line);
            break;
        case 2:
            block_size = stoi(line);
            break;
        case 3:
            associativity = stoi(line);
            break;
        case 4:
            replacement_policy = line;
            break;
        case 5:
            write_back_policy = line;
            break;
        default:
            cout << "Invalid file format" << endl;
            return nullptr;
        }
        i++;
    }
    file.close();
    // if associativity is 0 fully associative cache
    if (associativity == 0)
    {
        associativity = cache_size / block_size;
    }
    auto newCache = make_unique<cache>(cache_size, block_size, associativity, write_back_policy, replacement_policy);
    newCache->policy = makeReplacementPolicy(replacement_policy);
    int num_sets = cache_size / (block_size * associativity);
    for (int s = 0; s < num_sets; s++)
    {
        vector<unique_ptr<cache_line> > temp;
        for (int j = 0; j < associativity; j++)
        {
            temp.push_back(make_unique<cache_line>(block_size));
        }
        newCache->table[s] = std::move(temp);
    }

    return newCache;
}

void printCacheStatus(const cache *newCache)
{
    cout << "Cache Size: " << newCache->cache_size << endl;
    cout << "Block Size: " << newCache->block_size << endl;
    cout << "Associativity: " << newCache->associativity << endl;
    cout << "Replacement Policy: " << newCache->replacement_policy << endl;
    cout << "Write Back Policy: " << newCache->write_back_policy << endl;
}

void invalidateCache(cache *newCache)
{
    for (auto &[setIndex, lines] : newCache->table)
    {
        (void)setIndex;
        for (auto &line : lines)
        {
            line->setValid(false);
        }
    }
}

void printCacheStats(const cache *newCache)
{
    cout << "D-cache statistics:";
    cout << " Accesses=" << newCache->hits + newCache->misses;
    cout << " ,Hit=" << newCache->hits;
    cout << " ,Miss=" << newCache->misses;
    cout << " ,Hit Rate=" << fixed << setprecision(2) << (((newCache->hits + newCache->misses) != 0) ? ((float)(newCache->hits) / (newCache->hits + newCache->misses)) : 0) << endl;
}

void dumpCache(const cache *newCache, const string &file_name)
{
    ofstream file(file_name);

    for (const auto &[setIndex, lines] : newCache->table)
    {
        for (const auto &line : lines)
        {
            if (line->valid)
            {
                file << "Set: 0x" << hex << setIndex;
                file << " ,Tag: 0x";
                file << hex << stoul(line->tag, 0, 2);
                if (line->dirty)
                {
                    file << ", Dirty";
                }
                else
                {
                    file << ", Clean";
                }
                file << dec << endl;
            }
        }
    }
    file.close();
}
