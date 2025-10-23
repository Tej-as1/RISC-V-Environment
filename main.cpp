#include <iostream>
#include <string>
#include <sstream>
#include <memory>
#include "simulator.h"
#include "replacement_policy.h"

using namespace std;

static void printHelp()
{
    cout << "Commands:\n"
         << "  load <file>          Load an assembly program (.data/.text)\n"
         << "  run                  Run from the current PC (stops at breakpoints)\n"
         << "  step                 Execute a single instruction\n"
         << "  break <line>         Add a breakpoint at a source line\n"
         << "  delete <line>        Remove a breakpoint\n"
         << "  regs                 Print all 32 registers\n"
         << "  mem [addr]           Print memory (default 0x10000)\n"
         << "  stack                Print the call stack\n"
         << "  cache_sim enable [file]   Enable the D-cache (default config.txt)\n"
         << "  cache_sim disable         Disable the D-cache\n"
         << "  cache_sim status          Show cache enable status + config\n"
         << "  cache_sim invalidate      Invalidate all cache lines\n"
         << "  cache_sim dump [file]     Dump valid cache lines to a file\n"
         << "  cache_sim stats           Print hit/miss statistics\n"
         << "  help                 Show this help\n"
         << "  exit                 Quit\n";
}

int main(int argc, char **argv)
{
    cout << "RISC-V Simulator. Type 'help' for commands." << endl;
    bool cacheEnabled = false;
    unique_ptr<cache> dcache;
    bool programLoaded = false;

    if (argc >= 2)
    {
        if (loadProgram(argv[1]))
        {
            programLoaded = true;
            cout << "Loaded " << argv[1] << endl;
        }
        else
        {
            cout << "Failed to load " << argv[1] << endl;
        }
    }

    string line;
    while (true)
    {
        cout << "> ";
        if (!getline(cin, line))
            break;

        istringstream iss(line);
        string cmd;
        iss >> cmd;
        if (cmd.empty())
            continue;

        if (cmd == "exit" || cmd == "quit")
            break;
        else if (cmd == "help")
            printHelp();
        else if (cmd == "load")
        {
            string file;
            iss >> file;
            if (file.empty())
            {
                cout << "usage: load <file>" << endl;
                continue;
            }
            if (loadProgram(file))
            {
                programLoaded = true;
                cout << "Loaded " << file << endl;
            }
            else
                cout << "Failed to load " << file << endl;
        }
        else if (cmd == "run")
        {
            if (!programLoaded)
            {
                cout << "No program loaded (use: load <file>)" << endl;
                continue;
            }
            run(true, cacheEnabled, dcache.get());
        }
        else if (cmd == "step")
        {
            if (!programLoaded)
            {
                cout << "No program loaded (use: load <file>)" << endl;
                continue;
            }
            step(true, cacheEnabled, dcache.get());
        }
        else if (cmd == "regs")
            printRegs();
        else if (cmd == "mem")
        {
            string addrStr;
            iss >> addrStr;
            unsigned long addr = 0x10000;
            if (!addrStr.empty())
            {
                try
                {
                    addr = stoul(addrStr, 0, 0);
                }
                catch (const exception &)
                {
                    cout << "Invalid address: " << addrStr << endl;
                    continue;
                }
            }
            printMem(addr, 1);
        }
        else if (cmd == "break")
        {
            int ln;
            if (iss >> ln)
                addBreakpoint(ln);
            else
                cout << "usage: break <line>" << endl;
        }
        else if (cmd == "delete")
        {
            int ln;
            if (iss >> ln)
                removeBreakpoint(ln);
            else
                cout << "usage: delete <line>" << endl;
        }
        else if (cmd == "stack")
            showStack();
        else if (cmd == "cache_sim")
        {
            string sub;
            iss >> sub;
            if (sub == "enable")
            {
                string file;
                iss >> file;
                if (file.empty())
                    file = "config.txt";
                dcache = enableCache(file);
                if (dcache)
                {
                    cacheEnabled = true;
                    cout << "Cache Simulator Enabled" << endl;
                }
                else
                    cout << "Failed to enable cache (bad config: " << file << ")" << endl;
            }
            else if (sub == "disable")
            {
                cacheEnabled = false;
                cout << "Cache Simulator Disabled" << endl;
            }
            else if (sub == "status")
            {
                if (cacheEnabled && dcache)
                {
                    cout << "Cache Status: Enabled" << endl;
                    printCacheStatus(dcache.get());
                }
                else
                    cout << "Cache Status: Disabled" << endl;
            }
            else if (sub == "invalidate")
            {
                if (dcache)
                {
                    invalidateCache(dcache.get());
                    cout << "Cache Invalidated" << endl;
                }
                else
                    cout << "No cache configured" << endl;
            }
            else if (sub == "dump")
            {
                string file;
                iss >> file;
                if (file.empty())
                    file = "cache_dump.txt";
                if (dcache)
                {
                    dumpCache(dcache.get(), file);
                    cout << "Cache dumped to " << file << endl;
                }
                else
                    cout << "No cache configured" << endl;
            }
            else if (sub == "stats")
            {
                if (dcache)
                    printCacheStats(dcache.get());
                else
                    cout << "No cache configured" << endl;
            }
            else
                cout << "Unknown cache_sim subcommand: " << sub << endl;
        }
        else
            cout << "Unknown command: " << cmd << " (type 'help')" << endl;
    }
    return 0;
}
