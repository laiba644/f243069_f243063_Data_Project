#ifndef FILEIO_H
#define FILEIO_H

#include "Aircraft.h"
#include "ModuleC_HashTable.h"
#include "ModuleD_AVLTree.h"
#include <string>
using namespace std;

class FileIO {
public:
    static void saveRegistry(HashTable& registry, string filename);
    static void loadRegistry(HashTable& registry, string filename);
    static void saveLogs(AVLTree& logs, string filename);
    static void loadLogs(AVLTree& logs, string filename);
};

#endif