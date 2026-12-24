#include<iostream>
#include<fstream>
#include<sstream>
#include<string>
#include<vector>
int main(){
	std::ifstream file("TCS.NS");

	std::vector<double> days ,close;
	std::string line;
	std::getline(file,line);

	while(std::getline(file,line)){
		if(line.empty()) continue;

		std::stringstream ss(line);
		std::string day ,price ;
		std::getline(ss ,day,',');
		std::getline(ss ,price,',');

		days.push_back(std::stod(day));
		close.push_back(std::stod(price));
	}

	std::cout << "Row read "<<days.size() <<'\n';
	for(int i =0;i<days.size();i++){
		std::cout << i << " " << close[i] <<'\n';
	}
}