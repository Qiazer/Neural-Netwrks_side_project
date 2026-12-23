#include<iostream>
#include<vector>
#include<utility>
struct Matrix{
	int row;
	int col;
	std::vector<std::vector<float>> data;

	//for a NULL matrix ;
	Matrix(int r , int c) : row(r) , col(c) , data(r ,std::vector<float> (c,0.0f)) {};

	//general Matrix ;
	Matrix(int r , int c, std::vector<std::vector<float>> d) : row(r) , col(c) , data(std::move(d)) {} ;

	//Printing the matrix ;
	void print() {
		for(int i =0;i<data.size();i++){
			for(int j=0;j<data[0].size();j++){
				std::cout << data[i][j] << " ";
			}
			std::cout << "\n";
		}

		std::cout << "\n";
	}

	// another verison for print ;

	void print_mat() const{
		for(std::vector<float> row : data){
			for(int x : row){
				std::cout << x << " ";
			}
			std::cout << "\n";
		}

	}
};

int main(){
	std::cout << "Hello World !"<<std::endl;
	Matrix a(2,3);
	a.print();
	a.print_mat();
}