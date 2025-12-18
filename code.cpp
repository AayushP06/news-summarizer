#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <sstream>
#include <fstream>
#include <cstdlib>
using namespace std;


string runPythonSummarizerFromText(const string& content) {
    ofstream fout("temp.txt");
    fout << content;
    fout.close();

    system("python summarizer.py text < temp.txt > summary.txt");

    ifstream fin("summary.txt");
    string summary((istreambuf_iterator<char>(fin)), istreambuf_iterator<char>());
    fin.close();

    remove("temp.txt");
    return summary.empty() ? "Summary not available." : summary;
}

string runPythonSummarizerFromURL(const string& url) {
    string command = "python summarizer.py url \"" + url + "\" > summary.txt";
    system(command.c_str());

    ifstream fin("summary.txt");
    string summary((istreambuf_iterator<char>(fin)), istreambuf_iterator<char>());
    fin.close();

    return summary.empty() ? "Summary not available." : summary;
}


class Article {
protected:
    string title;
    string content;
    string category;
public:
    Article(string t, string c, string cat)
        : title(t), content(c), category(cat) {}

    virtual void display() {
        cout << "\n📰 " << title << " [" << category << "]\n";
        cout << "Content: " << content << "\n";
    }

    string getCategory() const { return category; }
    string getTitle() const { return title; }
    string getContent() const { return content; }
};


class SummarizedArticle : public Article {
    string summary;
public:
    SummarizedArticle(string t, string c, string cat)
        : Article(t, c, cat) {}

    void generateSummaryFromText() {
        cout << "\n⚙️ Generating AI summary from text...\n";
        summary = runPythonSummarizerFromText(content);
    }

    void generateSummaryFromURL() {
        cout << "\n🌐 Fetching article and generating summary from URL...\n";
        summary = runPythonSummarizerFromURL(content);
    }

    void display() override {
        cout << "\n🗞️ " << title << " [" << category << "]\n";
        cout << "AI Summary: " << summary << "\n";
    }
};

class User {
    string name;
    vector<string> interests;
public:
    User(string n, vector<string> i) : name(n), interests(i) {}

    bool isInterestedIn(const string& category) const {
        return find(interests.begin(), interests.end(), category) != interests.end();
    }

    string getName() const { return name; }
};


class NewsFeed {
    vector<SummarizedArticle> allArticles;

public:
    void addArticle(SummarizedArticle article, bool fromURL = false) {
        if (fromURL)
            article.generateSummaryFromURL();
        else
            article.generateSummaryFromText();

        allArticles.push_back(article);
    }

    void generateFeed(const User& user) {
        cout << "\n===== Personalized News Feed for " << user.getName() << " =====\n";
        bool found = false;

        for (auto& a : allArticles) {
            if (user.isInterestedIn(a.getCategory())) {
                a.display();
                found = true;
            }
        }

        if (!found)
            cout << "No articles match your interests.\n";
    }
};

int main() {
    NewsFeed nf;
    User u1("Aayush", {"Technology", "Sports", "Environment"});

    int choice;
    do {
        cout << "\n==============================";
        cout << "\n1. Add Article by Text";
        cout << "\n2. Add Article by URL";
        cout << "\n3. Show Personalized Feed";
        cout << "\n4. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string title, content, category;
            cout << "\nEnter article title: ";
            getline(cin, title);
            cout << "Enter full article content: ";
            getline(cin, content);
            cout << "Enter article category: ";
            getline(cin, category);

            SummarizedArticle newArticle(title, content, category);
            nf.addArticle(newArticle, false);
        }
        else if (choice == 2) {
            string title, url, category;
            cout << "\nEnter article title: ";
            getline(cin, title);
            cout << "Enter article URL: ";
            getline(cin, url);
            cout << "Enter article category: ";
            getline(cin, category);

            SummarizedArticle newArticle(title, url, category);
            nf.addArticle(newArticle, true);
        }
        else if (choice == 3) {
            nf.generateFeed(u1);
        }
        else if (choice == 4) {
            cout << "\n👋 Exiting program... Goodbye!\n";
        }
        else {
            cout << "\nInvalid choice! Try again.";
        }

    } while (choice != 4);

    return 0;
}
