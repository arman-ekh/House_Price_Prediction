#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <cmath>

using namespace std;


#define PRICE_INDEX 2
#define SQFT_LIVING 5
#define DATA_SET_SIZE 50


//lazy start
#define INIT_M 1
#define INIT_B 0

//learning rate
#define LEARNING_RATE 0.0001



struct house{
    double price;
    double sqft_living;

    house(double price , double sqft_living){
        this->sqft_living = sqft_living;
        this->price = price;
    };
};

vector<house*> data_set;

double m = INIT_M;
double b = INIT_B;


void add_house_to_dataset(house* house){
    data_set.push_back(house);
}

bool read_file(string file_name) {
    fstream fin;
    fin.open(file_name, ios::in);

    if (fin.is_open()) {

        int index = 0;
        vector<string> row;
        string line, word;

        while (getline(fin, line)) {
            if (index > DATA_SET_SIZE) {
                break;
            }

            row.clear();
            stringstream ss(line);

            while (getline(ss, word, ',')) {
                row.push_back(word);
            }

            if(row.size() != 21) continue;
                
            double price =0;
            double sqft_living = 0;
            
            try{
                price = stod(row[PRICE_INDEX]);
                sqft_living = stod(row[SQFT_LIVING]);

                house* h = new house(price/1000, sqft_living/1000);
                add_house_to_dataset(h);
                index++;

            }catch (const invalid_argument& e){
                cout << "invalid number\n";
            }
        

            
        }

        fin.close();
        return true;

    } else {
        cout << "file not found\n";
        cout << "example : .../House_Price_Prediction housing.csv --L\n";
        return false;
    }
}

double MSE(vector<double> predicted_price){
    double sum = 0;
    for(int i = 0 ; i < DATA_SET_SIZE ; i++){
        house *h = data_set.at(i);
        double a_price = h->price;
        double p_price = predicted_price.at(i);
        sum += pow((p_price - a_price) , 2);
    }

    return sum / DATA_SET_SIZE;
}

void predict_prices(vector<double>& predicted_price) {
    predicted_price.clear();

    for (size_t i = 0; i < data_set.size(); i++) {
        house* h = data_set[i];

        predicted_price.push_back(h->sqft_living * m + b);
    }
}


double db(vector<double>& predicted_price){
    double sum = 0;
    for(int i = 0 ; i < predicted_price.size() ; i++){
        sum += (predicted_price.at(i) - data_set.at(i)->price);
    }
    return (2 * sum) / DATA_SET_SIZE;
}

double dw(vector<double>& predicted_price){
    double sum = 0;
    for(int i = 0 ; i < predicted_price.size() ; i++){
        house *h = data_set.at(i);
        sum += (predicted_price.at(i) - h->price) * h->sqft_living;
    }
    return ((2 * sum) / DATA_SET_SIZE);
}

void gradient_descent(double db , double dw){
    b-= (db * LEARNING_RATE);
    m-= (dw * LEARNING_RATE);
}

int main(int argc, char* argv[]){
    
    if (argc < 3) {
        cout << "Usage: ./program <dataset.csv> <--L | --DT>\n";
        return 1;
    }

    string file_name = argv[1];
    string algorithm = argv[2];

    if (algorithm != "--L" && algorithm != "--DT") {
        cout << "Invalid algorithm flag!\n";
        return 1;
    }

    bool file_read = read_file( file_name);
    if(!file_read) return 0;
    
   
    if(algorithm == ("--L")){
        
        vector<double> predicted_price;
        predict_prices(predicted_price);
        cout << "initial MSE : "<<MSE(predicted_price) << "\n";

        for(int i = 0 ; i < 1000000 ; i++){
            predict_prices(predicted_price);
            double b_gradient = db(predicted_price);
            double m_gradient = dw(predicted_price);
            gradient_descent(b_gradient,m_gradient);    

            if(i % 100000 ==0) cout << "MSE : "<<MSE(predicted_price) << " | m: " << m
             << " | b: " << b << endl;
            //cout << "m: " << m << " b: "<< b <<endl;
        }


        predict_prices(predicted_price);
        cout << "final MSE : "<<MSE(predicted_price) << "\n";


        for(double price : predicted_price){
            cout << price << endl;
        }
    }

    

    //for (house* h : data_set) {
    //    if (h != nullptr) {
    //        cout << h->price << endl;
    //    }
    //}  
    
    for (house* h : data_set) {
        delete h;
    }

    data_set.clear();

    return 0;
}