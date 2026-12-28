#include <fstream>
#include <iostream>
#include <vector>
#include <sstream>
#include <string>

using namespace std;


#define PRICE_INDEX 2
#define SQFT_LIVING 5


void read_file(char** file_name) {
    fstream fin;
    fin.open(*file_name, ios::in);

    if (fin.is_open()) {

        int index = 0;
        vector<string> row;
        string line, word;

        while (getline(fin, line)) {
            if (index > 10) {
                break;
            }

            row.clear();
            stringstream ss(line);

            while (getline(ss, word, ',')) {
                row.push_back(word);
            }

            if(row.size() != 21) continue;
                
            cout << "----------\n";
            double price =0;
            double sqft_living = 0;
            
            try{
                price = stod(row[PRICE_INDEX]);
                sqft_living = stod(row[SQFT_LIVING]);

                cout << index <<": price { " << price << " }\n";
                cout << index << ": sqft_living { " << sqft_living << " }\n";
                index++;

            }catch (const invalid_argument& e){
                cout << "invalid number\n";
            }
        

            
        }

        fin.close();

    } else {
        cout << "file not found\n";
    }
}


int main(int argc, char* argv[]){
    char* file_name = argv[1];
    read_file( &file_name);

    return 0;
}