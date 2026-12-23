#include<iostream>
#include<vector>
#include<utility>
#include<stdexcept>
#include<iomanip>
#include<random>
std::random_device rd;
std::mt19937 gen(rd());
std::uniform_real_distribution<float> dist(-0.5f, 0.5f);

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
		for(const auto& row : data){
			for(const auto x : row){
				std::cout << x << " ";
			}
			std::cout << "\n";
		}
		std::cout << "\n";
	}
};

//add two matrix;
Matrix add(const Matrix &a ,const Matrix &b){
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


//subtract two matrix
Matrix subtract(const Matrix &a , const Matrix &b){
	if(a.row!=b.row || a.col!= b.col)
		throw std::invalid_argument("Size of both the matrix need to be same for addintion");
	
	Matrix c(a.row,a.col);
	
	for(int i =0 ; i<a.row;i++){
		for(int j = 0 ; j<a.col;j++){
			c.data[i][j]=a.data[i][j]-b.data[i][j];
		}
	}
	return  c;
}


// multiply two matrix;
Matrix multiply(const Matrix &a , const Matrix &b){

	if(a.col!=b.row){
		throw std::invalid_argument("Dimnesions of the matrices are not correct multiplication can not be perfomed ");
	}
	Matrix c(3,3);
	for(int i=0;i<a.row;i++){
		for(int j =0 ;j<b.col;j++){
			for(int k =0 ;k<a.col;k++){
				c.data[i][j]+= a.data[i][k]*b.data[k][j];
				// std::cout <<  a.data[j][k]*b.data[k][j]  << " \n";
			}
		}
	}
	return c;
}


// Scalar multiplication 

Matrix scalar_multiply(const Matrix& a ,const float x){
	Matrix c(a.row,a.col);

	for(int i=0;i<a.row;i++){
		for(int j =0 ;j<a.col;j++){
			c.data[i][j] = a.data[i][j]*x;
		}
	}
	return c;
}

// transpose 
Matrix transpose(const Matrix& a){
	Matrix c(a.col,a.row);
	for(int i =0 ;i<a.row;i++){
		for(int j=0;j<a.col;j++){
			c.data[j][i] = a.data[i][j];
		}
	}
	return c;
}

// Hadarmard product

Matrix hadamard(const Matrix &a , const Matrix &b){

	if(a.row!=b.row || a.col != b.col){
		throw std::invalid_argument("No valid matrices dimension of the matrix should be same ");
	}
	Matrix c(a.row,a.col);
	for(int i =0 ;i<a.row;i++){
		for(int j=0;j<a.col;j++){
			c.data[i][j] = a.data[i][j]*b.data[i][j];
		}
	}
	return c;
}

// ReLU 

Matrix relu(const Matrix &a){
	Matrix c(a.col,a.row);
	for(int i =0 ;i<a.row;i++){
		for(int j=0;j<a.col;j++){
			if(a.data[i][j]<0) c.data[i][j]=0;
			else c.data[i][j] =a.data[i][j];
		}
	}
	return c;
}

//to create random matrix 

Matrix random_mat(int row , int col){
	Matrix r(row , col);

	for(int i =0 ;i<row;i++){
		for(int j=0;j<col;j++){
			r.data[i][j] = dist(gen);
		}
	}
	return r;
}

int main(){
	std::cout<< std::fixed << std::setprecision(9);
	Matrix a({{1,2,3},{4,5,6},{7,8,9}});
	a.print_mat();
	Matrix b({{1,2,3},{-4,5,6},{7,8,9}});
	b.print_mat();
	Matrix c = add(a,b);
	c.print_mat();
	Matrix d = subtract(a,b);
	d.print_mat();
	Matrix e = multiply(a,b);
	e.print_mat();
	Matrix f = scalar_multiply(a,7);
	f.print_mat();
	Matrix g = transpose(f);
	g.print_mat();
	Matrix h = hadamard(f,g);
	h.print_mat();
	Matrix i = relu(b);
	i.print_mat();
	Matrix j = random_mat(2,3);
	j.print_mat();
}