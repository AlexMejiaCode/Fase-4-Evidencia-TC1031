/*
Descripción: Este programa lee el archivo SLL_equipo5.csv (ya previamente ordenado por IP's) 
y muestra las N direcciones IP de destino más repetidas utilizando las estructuras de datos maxheap y pair.

Autores:
- Jebrana Yatziri Balvanera Chumacero (A01803133)
- Alexander Mejia Tovar (A01803181)
- Marco Polo Peña Rivera (A01754314)

Fecha: 21 de noviembre de 2025

Liga a una versión en línea del proyecto en repl.it:
https://replit.com/join/jfzuyfguml-alexijia24
*/

#include <iostream>
#include <ctime>
#include <string>
#include <utility>
#include <algorithm>
#include <vector>
#include <fstream>
#include <sstream>

using std::cout;
using std::cin;
using std::string;
using std::vector;
using std::pair;

// Struct representing an IP address
struct ip {
    int o1;
    int o2;
    int o3;
    int o4;
};

// Struct representing a log event (connection between two nodes)
// ts: Date-time of the event as ctime's tm (check docs: https://cplusplus.com/reference/ctime/tm/)
// ip_o: IP of the origin node
// port_o: Port of the origin node
// domain_o: Domain of the origin node
// ip_d: IP of the destination node
// port_d: Port of the destination node
// domain_d: Domain of the destination node
struct event {
  struct std::tm ts;
  struct ip ip_o;
  string port_o;
  string domain_o;
  struct ip ip_d;
  string port_d;
  string domain_d;
};

// Overload of << operator for struct ip
// If IP starts with 0 (o1 == 0) prints '-' instead
std::ostream& operator<<(std::ostream &os, const ip &i) {
    if(i.o1 == 0) {
        os << "-";
    } else {
       os << i.o1 << "." << i.o2 << "." << i.o3 << "." << i.o4;   
    }
    return os;
}

// Overload of << operator for struct event
// Prints event using same format as log
std::ostream& operator<<(std::ostream &os, const event &e) {
    char date_output[20];
    strftime(date_output, 20, "%d-%m-%Y,%T", &e.ts);
    os << date_output << "," << e.ip_o << "," << e.port_o << "," 
		<< e.domain_o << "," << e.ip_d << "," << e.port_d << "," 
		<< e.domain_d;
    return os;
}

// Overload of << operator for pair<ip, int>
std::ostream& operator<<(std::ostream &os, const pair<ip, int> &p) {
    os << p.first << ": " << p.second; // ip: count
    return os;
}

// TODO
// Overload of < operator for pair<ip, int>
// Will be used by make_heap to determine max value
// Should compare pairs based on their counts
bool operator<(const pair<ip, int> &p1, const pair<ip, int> &p2)
{
    return false;
}

// Function to parse an IP string into an ip struct
ip parseIP(string ip) {
  int portIndex = 0;
  int stringIndex = 0;
  struct ip parsedIP{};
  string portData{};
  // While the port index is less than 4, keep parsing the IP
  while (portIndex < 4) {
    // While the string index is less than the size of the IP and the character is not a dot, keep appending the character to the port data
    while (stringIndex < ip.size() && ip[stringIndex] != '.') {
      portData.append(ip.substr(stringIndex, 1));
      ++stringIndex;
    }
    // Switch case to assign the port data to the corresponding octet of the IP
    switch(portIndex) {
      case 0:
        parsedIP.o1 = std::stoi(portData);
        break;
      case 1:
        parsedIP.o2 = std::stoi(portData);
        break;
      case 2:
        parsedIP.o3 = std::stoi(portData);
        break;
      case 3:
        parsedIP.o4 = std::stoi(portData);
    }
    ++portIndex;
    ++stringIndex;
    // Clear the port data to parse the next octet
    portData.clear();
  }
  return parsedIP;
}

// Overload of == operator for struct ip
// to compare whether two IP's are equal
bool operator==(const struct ip &ip1, const struct ip &ip2) {
  return ip1.o1 == ip2.o1 && ip1.o2 == ip2.o2 && ip1.o3 == ip2.o3 && ip1.o4 == ip2.o4;
}

// Function to convert an IP struct into a string
string IPtoString (const struct ip IP) {
    return std::to_string(IP.o1) + "." + std::to_string(IP.o2) + "." + std::to_string(IP.o3) + "." + std::to_string(IP.o4);
}

// Function to normalize the spacing of the output for a better visualization
string normalizeSpacing (const string &str, int stringSize, int maxSize) {
    string spacing = "";
     // If the string is smaller than the max size, append spaces to it to normalize the spacing
    for (int i = stringSize; i < maxSize; ++i)
        spacing.append(" ");
    return spacing;
}

// Function to count the number of characters of an IP
int countIPcharacters (const struct ip IP) {
    string IPstring = std::to_string(IP.o1) + "." + std::to_string(IP.o2) + "." + std::to_string(IP.o3) + "." + std::to_string(IP.o4);
    return IPstring.size();
}

int main()
{
    // Declare vector of pairs of <ip, int>
    vector<pair<ip, int>> v{};
    // Open the log
    std::ifstream inputFile("SLL_equipo5.csv");

    if (!inputFile.is_open()) {
        std::cout << "Error opening the file" << std::endl;
        return 1;
    }

    cout << "File opened successfully" << std::endl;

    std::string line;
    int vector_index = 0;
    int field_index = 0;
    ip parsedIP{};

    while (std::getline(inputFile, line)) {
        std::stringstream ss(line);
        std::string field;
        
        while (std::getline(ss, field, ',')) {
            // For each unique destination ip create a pair<ip, int>
            // First element of pair will store destination ip
            // Second element of pair will store counter for that ip
            if (field_index == 5) {
                parsedIP = parseIP(field);
                if (v.empty())
                    v.push_back(std::make_pair(parsedIP, 1));
                else if (v[vector_index].first == parsedIP)
                    v[vector_index].second++;
                else {
                    v.push_back(std::make_pair(parsedIP, 1));
                    ++vector_index;
                }
            }
            ++field_index;
        }
        field_index = 0;
    }

    cout << "Data read successfully" << std::endl;

    inputFile.close();

    // Lambda function to compare pairs based on their counts
    auto compareIPs = [&] (const pair<ip, int> &p1, const pair<ip, int> &p2) {
        return p1.second < p2.second;
    };
    
    // Rearrange the vector into a max heap based on the counts of the IPs
    std::make_heap(v.begin(), v.end(), compareIPs);
    cout << "Heap created successfully" << std::endl;
    
    // Ask the user for a number N
    bool inputValid = false;
    int N;
    // While the input is not valid, keep asking for it
    while (!inputValid) {
        try {
            cout << "Enter the number of elements to list the IP's in descending order: ";
            cin >> N;
            if (N < 1 || N > v.size())
                // If the input is not within the range of IP's collected, throw an exception
                throw std::invalid_argument("Invalid input");
            inputValid = true;
        } catch(const std::invalid_argument& e) {
            // If the input is not within the range of IP's collected, print such error message
            std::cout << "Input is not within the range of IP's collected (0, " << v.size() << "], try again" << std::endl;
        } catch(const std::exception& e) {
            // If the input is not a number, print such error message
            std::cout << "Invalid input, try again" << std::endl;
        }   
    }

    cout << std::endl << "Top " << N << " most repeated IP(s):" << std::endl;

    // Variables to normalize the spacing of the output for a better visualization
    string IPspacing = "";
    string indexSpacing = "";
    string repetitionSpacing = "";

    int maxIndexSize = std::to_string(v.size()).length();
    int maxRepetitionSize = std::to_string(v.front().second).length();

    // Pop the heap N times to get the top N elements
    for (int i = 0; i < N; ++i) {
         // Pop the heap to get the top element to the back of the vector
        std::pop_heap(v.begin(), v.end(), compareIPs);
        // Normalize the spacing of the output for a better visualization
        // IP spacing is normalized based on the number of characters of the IP (16 characters: 3 digits per octet + 3 dots)
        IPspacing = normalizeSpacing(IPtoString(v.back().first), countIPcharacters(v.back().first), 16);
        // Index spacing is normalized based on the number of characters of the max index (number of digits of the max index possible)
        indexSpacing = normalizeSpacing(std::to_string(i + 1), std::to_string(i + 1).size(), maxIndexSize);
        // Repetition spacing is normalized based on the number of characters of the max count contained in the pairs
        repetitionSpacing = normalizeSpacing(std::to_string(v.back().second), std::to_string(v.back().second).size(), maxRepetitionSize);
         // Print the top element
        cout << i + 1 << ". " << indexSpacing;
        cout << "IP " << v.back().first << IPspacing;
        cout << "Repeated " << v.back().second << repetitionSpacing;
        cout << " time(s)" << std::endl;
         // Remove the top element from the heap to get the next top element and avoid heap corruption
        v.pop_back();
    }

    cout << std::endl << "Program finished ";
    
    return 0;
}