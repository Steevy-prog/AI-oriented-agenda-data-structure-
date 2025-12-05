#include<iostream>
#include<memory>
#include<vector>
#include"AVL.h"
#include"Heap.h"
#include"Hybrid.h"
#include"LightHybrid.h"
using namespace std;


class DataStructure {
public:
    static shared_ptr<DataStructureS> createEntry(const int& type) {
        switch(type){
            case 2:
                return make_shared<AVL>();
            case 3:
                return make_shared<Heap>();
            case 4:{
                return make_shared<LightAgenda>();
            }
            case 5:
                return make_shared<HybridAgenda>();
            default:
                return nullptr;
        }
    }
};
