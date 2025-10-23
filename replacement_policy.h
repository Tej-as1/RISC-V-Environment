#pragma once

#include <vector>
#include <memory>
#include <string>
#include <climits>
#include <cstdlib>
#include "cache_simulator.h"

using namespace std;

class ReplacementPolicy
{
public:
    virtual ~ReplacementPolicy() = default;
    virtual int victim(const vector<unique_ptr<cache_line> > &set) = 0;
    virtual void onAccess(cache_line &line) = 0;
    virtual void onInsert(cache_line &line) = 0;
    virtual string name() const = 0;
};

inline int oldestIndex(const vector<unique_ptr<cache_line> > &set)
{
    int chosen = 0;
    int best = INT_MAX;
    for (int i = 0; i < (int)set.size(); i++)
    {
        if (set[i]->toa < best)
        {
            best = set[i]->toa;
            chosen = i;
        }
    }
    return chosen;
}

class Fifo : public ReplacementPolicy
{
    int timer = 0;

public:
    int victim(const vector<unique_ptr<cache_line> > &set) override { return oldestIndex(set); }
    void onAccess(cache_line &) override {}
    void onInsert(cache_line &line) override { line.toa = ++timer; }
    string name() const override { return "FIFO"; }
};

class Lru : public ReplacementPolicy
{
    int timer = 0;

public:
    int victim(const vector<unique_ptr<cache_line> > &set) override { return oldestIndex(set); }
    void onAccess(cache_line &line) override { line.toa = ++timer; }
    void onInsert(cache_line &line) override { line.toa = ++timer; }
    string name() const override { return "LRU"; }
};

class Random : public ReplacementPolicy
{
public:
    int victim(const vector<unique_ptr<cache_line> > &set) override { return rand() % (int)set.size(); }
    void onAccess(cache_line &) override {}
    void onInsert(cache_line &) override {}
    string name() const override { return "RANDOM"; }
};

inline unique_ptr<ReplacementPolicy> makeReplacementPolicy(const string &name)
{
    if (name == "LRU")
        return make_unique<Lru>();
    if (name == "FIFO")
        return make_unique<Fifo>();
    if (name == "RANDOM")
        return make_unique<Random>();
    return nullptr;
}
