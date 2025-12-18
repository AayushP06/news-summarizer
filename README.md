# News Summarizer OOPs Project

A comprehensive news summarization application combining C++ object-oriented programming with Python AI capabilities to fetch, extract, and summarize news articles using transformer models.

## Project Overview

This project integrates C++ and Python to create an intelligent news summarization system. It demonstrates object-oriented programming principles while leveraging modern AI models for text summarization.

### Features

- **AI-Powered Summarization**: Uses DistilBART transformer model for accurate text summarization
- **Multi-Source Support**: Fetch news from Google News and process article URLs
- **Fallback Extraction**: If primary extraction fails, uses BeautifulSoup as a fallback
- **Chunk Processing**: Handles long texts by breaking them into manageable chunks
- **OOP Architecture**: Demonstrates inheritance, polymorphism, and class hierarchies in C++
- **User Interests**: Filters news based on user interests and categories

## Project Structure

```
OOPs-Project/
├── code.cpp              # C++ main program with OOP implementation
├── summarizer.py         # Python module for AI summarization
├── summary.txt           # Output file for summaries
└── newsenv/             # Python virtual environment
```

## Requirements

### Python Dependencies

- transformers
- newspaper3k
- GoogleNews
- beautifulsoup4
- lxml
- requests
- torch
- PyYAML

### C++ Compiler

- g++ (MinGW on Windows, GCC on Linux/Mac)

## Installation

### 1. Clone the Repository

```bash
git clone https://github.com/yourusername/OOPs-Project.git
cd OOPs-Project
```

### 2. Set Up Python Virtual Environment

```bash
python -m venv newsenv
```

**Activate Virtual Environment:**

- **Windows (Command Prompt)**:
  ```bash
  newsenv\Scripts\activate.bat
  ```

- **Windows (PowerShell)**:
  ```bash
  newsenv\Scripts\Activate.ps1
  ```

- **Linux/Mac**:
  ```bash
  source newsenv/bin/activate
  ```

### 3. Install Python Dependencies

```bash
pip install -r requirements.txt
```

Or install manually:

```bash
pip install transformers newspaper3k GoogleNews beautifulsoup4 lxml requests torch pyyaml
```

## Usage

### Running the Python Summarizer

```bash
python summarizer.py
```

### Compiling and Running C++ Program

**Compile:**
```bash
g++ -o code code.cpp
```

**Run:**
```bash
code.exe
```

## Classes and Architecture

### C++ OOP Design

- **Article**: Base class representing a news article
- **SummarizedArticle**: Derived class that extends Article with AI summarization
- **User**: Represents users with interests
- **NewsFeed**: Manages collections of articles and user preferences

## How It Works

1. **Text Extraction**: The C++ program calls the Python summarizer to extract text from URLs
2. **Summarization**: Python uses the DistilBART model to generate concise summaries
3. **Output**: Summaries are written to `summary.txt` and displayed in the console
4. **Filtering**: Articles are filtered based on user interests and categories

## Functions

### Python Module (`summarizer.py`)

- `summarize_text(text)`: Summarizes input text using AI model
- `summarize_url(url)`: Extracts and summarizes content from a URL
- `search_and_summarize(topic)`: Searches Google News and summarizes top articles
- `extract_text_fallback(url)`: Fallback text extraction using BeautifulSoup
- `clean_url(url)`: Removes tracking parameters from URLs

### C++ Classes

- `Article.display()`: Display article information
- `SummarizedArticle.generateSummaryFromText()`: Generate summary from text
- `SummarizedArticle.generateSummaryFromURL()`: Generate summary from URL
- `NewsFeed.addArticle()`: Add articles to the feed

## Pushing to GitHub

### Prerequisites

1. Install Git: https://git-scm.com/
2. Create a GitHub account: https://github.com
3. Create a new repository on GitHub (do NOT initialize with README)

### Setup and Push

```bash
# Initialize git repository (if not already done)
git init

# Add all files to staging
git add .

# Create initial commit
git commit -m "Initial commit: News Summarizer OOPs Project"

# Add remote repository
git remote add origin https://github.com/yourusername/OOPs-Project.git

# Push to GitHub
git branch -M main
git push -u origin main
```

### For Future Updates

```bash
git add .
git commit -m "Your commit message here"
git push
```

## Example Output

```
🔍 Searching latest news about: Technology...

📰 1. Latest AI Breakthrough
🌐 Fetching article and generating summary from URL...

🗞️ Latest AI Breakthrough [Technology]
AI Summary: Researchers have achieved a significant milestone in artificial intelligence, demonstrating improved accuracy in language understanding tasks...
```

## Dependencies Graph

```
code.cpp
  └── calls Python
      └── summarizer.py
          ├── transformers (DistilBART)
          ├── newspaper3k
          ├── GoogleNews
          └── beautifulsoup4
```



## Future Enhancements

- Add database support for storing articles
- Implement web interface using Flask/Django
- Add multi-language summarization support
- Optimize model for faster inference
- Add user authentication and personalization

## Contributing

Contributions are welcome! Please follow these steps:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/YourFeature`)
3. Commit your changes (`git commit -m 'Add YourFeature'`)
4. Push to the branch (`git push origin feature/YourFeature`)
5. Open a Pull Request

## License

This project is open source and available under the MIT License.

## Author

Aayush


