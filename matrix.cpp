#include<iostream>
#include<vector>
#include<utility>
#include<stdexcept>
#include<iomanip>

struct Matrix{
	int row;
	int col;
	std::vector<std::vector<float>> data;

	//for a NULL matrix ;
	Matrix(int r , int c) : row(r) , col(c) , data(r ,std::vector<float> (c,0.0f)) {};

	//general Matrix ;
	Matrix(std::vector<std::vector<float>> d) : row(d.size()) , col(d[0].size()) , data(std::move(d)) {} ;


	//printig matrix ;
	void print_mat() const{
		for(std::vector<float> row : data){
			for(float x : row){
				std::cout << x << " ";
			}
			std::cout << "\n";
		}
		std::cout << "\n";
	}
};

Matrix add(Matrix &a , Matrix &b){
	if(a.row!=b.row || a.col!= b.col)
		throw std::invalid_argument("Size of both the matrix need to be same for addintion");
	
	Matrix c(a.row,a.col);
	
	for(int i =0 ; i<a.row;i++){
		for(int j = 0 ; j<a.col;j++){
			c.data[i][j]=a.data[i][j]+b.data[i][j];
		}
	}
	return  c;
}

int main(){
	std::cout<< std::fixed << std::setprecision(9);
	Matrix a({{1,2,3},{4,5,6},{7,8,9}});
	a.print_mat();
	Matrix b({{1,2,3},{4,5,6},{7,8,9}});
	b.print_mat();
	Matrix c = add(a,b);
	c.print_mat();

}