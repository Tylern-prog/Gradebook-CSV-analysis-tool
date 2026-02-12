#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <map>
#include <algorithm>
#include <numeric>
#include <iomanip>
#include <cctype>

using namespace std;

static string trim(const string& s) {
    int i = 0;
    int j = s.size() - 1;
    while (i <= j && isspace(s[i])) i++;
    while (j >= i && isspace(s[j])) j--;
    if (i > j) return "";
    return s.substr(i, j - i + 1);
}

static bool splitCSV(const string& line, string& a, string& b, string& c, string& d) {
    // csv just has 4 comma separated fields
    stringstream ss(line);
    if (!getline(ss, a, ',')) return false;
    if (!getline(ss, b, ',')) return false;
    if (!getline(ss, c, ',')) return false;
    if (!getline(ss, d, ',')) return false;
    // anything extra is invalid
    string extra;
    if (getline(ss, extra, ',')) return false;
    a = trim(a); b = trim(b); c = trim(c); d = trim(d);
    return true;
}

struct Stats {
    int n = 0;
    double mean = 0;
    double median = 0;
    double mn = 0;
    double mx = 0;
};

static Stats computeStats(vector<double> v) {
    Stats s;
    if (v.empty()) return s;

    s.n = v.size();
    s.mn = *min_element(v.begin(), v.end());
    s.mx = *max_element(v.begin(), v.end());
    s.mean = accumulate(v.begin(), v.end(), 0.0) / v.size();
    sort(v.begin(), v.end());
    if (v.size() % 2 == 1) {
        s.median = v[v.size() / 2];
    } else {
        int mid = v.size() / 2;
        s.median = (v[mid - 1] + v[mid]) / 2.0;
    }
    return s;

}

static char letterGrade(double avg) {
    if (avg >= 90) return 'A';
    if (avg >= 80) return 'B';
    if (avg >= 70) return 'C';
    if (avg >= 60) return 'D';
    return 'F';

}

int main(int argc, char** argv) {
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " <grades.csv> [--top N]\n";
        return 1;
    }
    string path = argv[1];
    int N = 0;
    if (argc == 4 && string(argv[2]) == "--top") {
        N = atoi(argv[3]);
        if (N < 0) N = 0;
    }
    ifstream file(path);
    if (!file) {
        cerr << "Error: could not open file: " << path << "\n";
        return 1;
    }
    string header;
    if (!getline(file, header)) {
        cerr << "Error: empty file.\n";
        return 1;
    }
    vector<double> allScores;
    // each assignment has a list of scores
    map<string, vector<double>> byAssignment;

    // each student ID is asociated with a list of scores
    unordered_map<string, vector<double>> byStudent;

    // each student ID has a name
    unordered_map<string, string> studentName;

    string line;
    int badRows = 0;

    while (getline(file, line)) {
        line = trim(line);
        if (line.empty()) continue;

        string id, name, assignment, scoreStr;
        if (!splitCSV(line, id, name, assignment, scoreStr)) {
            badRows++;
            continue;
        }

        double score;
        try {
            score = stod(scoreStr);
        } catch (...) {
            badRows++;
            continue;
        }

        allScores.push_back(score);
        byAssignment[assignment].push_back(score);
        byStudent[id].push_back(score);
        studentName[id] = name;
    }

    if (allScores.empty()) {
        cerr << "Err: no valid rows found.\n";
        return 1;
    }

    //overall statistics
    Stats overall = computeStats(allScores);
    cout << "\n=== Overall Statistics ===\n";
    cout << "Count:  " << overall.n << "\n";
    cout << "Mean:   " << overall.mean << "\n";
    cout << "Median: " << overall.median << "\n";
    cout << "Min:    " << overall.mn << "\n";
    cout << "Max:    " << overall.mx << "\n";

    // statistics per assignment
    cout << "\n=== per assignment Statistics ===\n";
    for (auto& kv : byAssignment) {
        const string& a = kv.first;
        Stats st = computeStats(kv.second);
        cout << a
             << " |n = " << st.n
             << " mean = " << st.mean
             << " med = " << st.median
             << " min = " << st.mn
             << " max = " << st.mx << "\n";
    }
    // averages of students and distribution of grades 
    unordered_map<char, int> gradeCount;
    vector<pair<string, double>> avgs; //  student ID + average
    avgs.reserve(byStudent.size());

    for (auto& i : byStudent) {
        const string& id = i.first;
        const vector<double>& scores = i.second;
        double avg = accumulate(scores.begin(), scores.end(), 0.0) / scores.size();
        avgs.push_back({id, avg});
        gradeCount[letterGrade(avg)]++;
    }

    cout << "\nLetter Grade Distribution\n";
    cout << "A: " << gradeCount['A'] << "\n";
    cout << "B: " << gradeCount['B'] << "\n";
    cout << "C: " << gradeCount['C'] << "\n";
    cout << "D: " << gradeCount['D'] << "\n";
    cout << "F: " << gradeCount['F'] << "\n";

    // top students according to input
    if (N > 0) {
        sort(avgs.begin(), avgs.end(),
             [](const pair<string,double>& x, const pair<string,double>& y) {
                 if (x.second != y.second) return x.second > y.second;
                 return x.first < y.first;
             });

        if (N > (int)avgs.size()) N = (int)avgs.size();

        cout << "\n=== Top " << N << " Students (by Average) ===\n";
        for (int i = 0; i < N; i++) {
            string id = avgs[i].first;
            double avg = avgs[i].second;
            cout << (i + 1) << ") " << studentName[id]
                 << " (" << id << ") avg=" << avg
                 << " grade=" << letterGrade(avg) << "\n";
        }
    }

    if (badRows > 0) {
        cout << "\nNote: skipped " << badRows << " invalid row(s).\n";
    }
    return 0;
}
