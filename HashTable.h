#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "/home/f-tima/Escritorio/PRA/pract1/PRA_2627_P1/ListLinked.h" 
using namespace std;

template <typename V>
class HashTable: public Dict<V> {

    private:
	    int n;
	    int max;
	    ListLinked<TableEntry<V>>* table;
	    int h(string key){
	    	int suma=0;
		for (size_t i=0;i<key.length();i++){
			suma+=int(key.at(i));
		}
		return suma % max;
	    
	    
	    }

    public:
        //Métodos de Dict.h
	
	void insert(string key, V value) override{
		int cubeta = h(key); //Averiguar en qué cubeta le corresponde el valor
		TableEntry<V> entry(key, value); //Crear la entrada de la clave y el valor (función TableEntry)
		if (table[cubeta].search(entry) != -1){ //Usando la función search de ListLinked.h, utilizando el operador != de TableEntry.h
			throw runtime_error("La clave " + key + "no está en el diccionario");
		}
		table[cubeta].prepend(entry);
		n++;

	
	}
	V search(string key) override{
		int cubeta = h(key); //llamar a h(key) para que devuelva en qué cubeta está la clave
		int pos = table[cubeta].search(TableEntry<V>(key));//Con la cubeta, acceder a la tabla y esa cubeta, para luego buscar, una vez localizada la cubeta, qué elemento de la lista enlazada está relacionada con la clave
		if (pos==-1){ //No existe
			throw runtime_error("La clave "+ key +" no está en el diccionario");
		}
		TableEntry<V> encontrado = table[cubeta].get(pos);
		return encontrado.value;



	
	}
	V remove(string key) override{
		int cubeta = h(key);
		int pos = table[cubeta].search(TableEntry<V>(key));
		if (pos==-1){
			throw runtime_error("La clave " + key + " no está en el diccionario");
		}
		
		TableEntry<V> borrado = table[cubeta].remove(pos);
		n--;
		return borrado.value;

	
	}
	int entries(){
		return n;
	
	}
	    
	//Métodos de HashTable    
	    
	HashTable(int size){
		table = new ListLinked<TableEntry<V>>[size];
		n=0;
		max=size;
	
	}
	~HashTable(){
		delete[] table;
	}
	int capacity(){
		return max;
	}

	V operator[](string key){
		return search(key);
	
	}
	friend ostream& operator<<(ostream &out, const HashTable<V> &th){
		out << "Tabla Hash (número de elementos: " << th.n << ", tamaño/número de cubetas: " << th.max << " )\n";
		for (int i=0;i<th.max;i++){
			out << "Cubeta " << i << ": " << th.table[i] << endl;
		
		}
		return out;
	}

        
};

#endif
