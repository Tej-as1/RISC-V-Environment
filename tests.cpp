#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include "cache_simulator.h"
#include "replacement_policy.h"

static int testsRun = 0;
static int testsFailed = 0;

#define CHECK(cond)                                                           \
    do                                                                        \
    {                                                                         \
        ++testsRun;                                                           \
        if (!(cond))                                                          \
        {                                                                     \
            ++testsFailed;                                                    \
            std::cout << "FAIL: " << #cond << " (line " << __LINE__ << ")\n"; \
        }                                                                     \
    } while (0)

int main()
{
    {
        cache_line cl(16);
        CHECK(cl.data.size() == 16);
        CHECK(cl.valid == false);
        CHECK(cl.dirty == false);
    }

    {
        auto p = makeReplacementPolicy("LRU");
        CHECK(p != nullptr);
        CHECK(p->name() == "LRU");
        CHECK(makeReplacementPolicy("FIFO")->name() == "FIFO");
        CHECK(makeReplacementPolicy("RANDOM")->name() == "RANDOM");
        CHECK(makeReplacementPolicy("BOGUS") == nullptr);
    }

    {
        std::vector<std::unique_ptr<cache_line> > set;
        for (int i = 0; i < 3; ++i)
            set.push_back(std::make_unique<cache_line>(8));

        Lru lru;
        lru.onInsert(*set[0]);
        lru.onInsert(*set[1]);
        lru.onInsert(*set[2]);
        lru.onAccess(*set[0]);
        CHECK(lru.victim(set) == 1);

        std::vector<std::unique_ptr<cache_line> > set2;
        for (int i = 0; i < 3; ++i)
            set2.push_back(std::make_unique<cache_line>(8));

        Fifo fifo;
        fifo.onInsert(*set2[0]);
        fifo.onInsert(*set2[1]);
        fifo.onInsert(*set2[2]);
        fifo.onAccess(*set2[0]);
        CHECK(fifo.victim(set2) == 0);
    }

    {
        std::ofstream cfg("test_config.tmp");
        cfg << "64\n16\n2\nLRU\nWB\n";
        cfg.close();

        auto c = enableCache("test_config.tmp");
        CHECK(c != nullptr);
        CHECK(c->cache_size == 64);
        CHECK(c->block_size == 16);
        CHECK(c->associativity == 2);
        CHECK(c->replacement_policy == "LRU");
        CHECK(c->write_back_policy == "WB");
        CHECK(c->policy != nullptr);
        CHECK(c->policy->name() == "LRU");
        CHECK(c->table.size() == 2);
        CHECK(c->table[0].size() == 2);
    }

    std::cout << (testsRun - testsFailed) << "/" << testsRun << " checks passed\n";
    return testsFailed == 0 ? 0 : 1;
}
