#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"
using namespace std;

template <typename V>
class BSTreeDict: public Dict<V> {

    private:
        BSTree<TableEntry<V>>* tree;

    public:
	//Métodos de Dict.h
	int entries() override{
		return tree->size();
	}
	void insert(string key, V value) override{
		TableEntry<V> nuevo(key, value);
		tree->insert(nuevo);
	}

	V search(string key) override{
		TableEntry<V> nuevo(key);
		return tree->search(nuevo).value;
	}
	V remove(string key) override{
		TableEntry<V> entrada(key);
		V valor = tree->search(entrada).value;
		tree->remove(entrada);
		return valor;
	}

	//Métodos propios
        BSTreeDict(){
		tree= new BSTreeDict<TableEntry<V>>();
	}
	~BSTreeDict(){
		delete tree;
	}
	V operator[](string key){
		return search(key);
	}
	friend ostream& operator<<(ostream &out, const BSTreeDict<V> &bs){
		out << *(bs.tree);
		return out;
	}
        
};

#endif
