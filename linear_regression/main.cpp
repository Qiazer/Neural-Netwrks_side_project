#include<iostream>
#include<fstream>
#include<sstream>
#include<string>
#include<vector>
#include<iomanip>

double summation(const std::vector<double>& a){
	
	long double sum =0 ;
	for(size_t i=0;i<a.size();i++){
		sum+=a[i];
	}
	return sum ;
}

double summation_X_Y(const std::vector<double>& a ,const std::vector<double>& b){
	long double sum =0 ;
	for(size_t i=0;i<a.size();i++){
		sum+=a[i]*b[i];
	}
	return sum ;
}

long double sqaure_sum(const std::vector<double>& days){
	long double sum =0 ;
	for(size_t i=0;i<days.size();i++){
		sum+=days[i]*days[i];
	}
	return sum ;
}

long double get_A(const std::vector<double>& close ,const std::vector<double>& days){
	long double sum_Y = summation(close);
	long double sum_X = summation(days);
	long double sum_X2 = sqaure_sum(days);
	long double sum_X_Y = summation_X_Y(days ,close);
	long double sum_X_2 = sum_X*sum_X;
	long long n = days.size();

	long double a =(sum_Y*sum_X2-sum_X*sum_X_Y)/(n*sum_X2 -sum_X_2);
	return a;

}

long double get_B(const std::vector<double>& close ,const std::vector<double>& days){
	long double sum_Y = summation(close);
	long double sum_X = summation(days);
	long double sum_X2 = sqaure_sum(days);
	long double sum_X_Y = summation_X_Y(days ,close);
	long double sum_X_2 = sum_X*sum_X;
	long long n = days.size();

	long double b =(n*sum_X_Y - (sum_X*sum_Y))/(n*sum_X2-sum_X_2);
	return b;
}

int main(){
	std::cout <<std::fixed <<std::setprecision(9);
	std::ifstream file("TCS.NS");

	std::vector<double> days ,close;
	std::string line;
	std::getline(file,line);
	int day_passed =0;
	while(std::getline(file,line)){
		if(line.empty()) continue;

		std::stringstream ss(line);
		std::string day ,price ;
		std::getline(ss ,day,',');
		std::getline(ss ,price,',');

		days.push_back(day_passed++);
		close.push_back(std::stod(price));
	}

	std::cout << "Row read "<<days.size() <<'\n';
	for(int i =0;i<days.size();i++){
		std::cout << days[i] << " " << close[i] <<'\n';
	}

	long double A =get_A(close , days);
	long double B =get_B(close , days);

	std::cout << A << " " << B <<'\n';

	std::ofstream out("data.csv");

	out << "days,close\n";

	for(int i =0;i<days.size();i++){
		out << days[i] <<','<<A+B*days[i]<<'\n';
	}
}