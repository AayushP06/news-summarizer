import sys
from transformers import pipeline
from newspaper import Article
from GoogleNews import GoogleNews
import re
import requests
from bs4 import BeautifulSoup


summarizer = pipeline("summarization", model="sshleifer/distilbart-cnn-6-6")


def summarize_text(text):
    text = text.strip()
    if not text:
        return "⚠️ No text found to summarize."

    max_len = 900
    chunks = [text[i:i + max_len] for i in range(0, len(text), max_len)]
    final_summary = ""

    for chunk in chunks:
        summary = summarizer(chunk, max_length=150, min_length=60, do_sample=False)
        final_summary += summary[0]['summary_text'] + " "

    return final_summary.strip()


def clean_url(url):
    """Remove tracking parameters (&, %3F, %26, etc.)"""
    return re.split(r'&|%3F|%26', url)[0]


def extract_text_fallback(url):
    """Used if newspaper3k fails to extract text"""
    try:
        r = requests.get(url, headers={"User-Agent": "Mozilla/5.0"})
        soup = BeautifulSoup(r.text, "html.parser")
        paragraphs = [p.get_text() for p in soup.find_all("p")]
        return " ".join(paragraphs)
    except:
        return ""


def summarize_url(url):
    url = clean_url(url)

    try:
        article = Article(url)
        article.download()
        article.parse()

        text = article.text.strip()

        if not text:
            print("⚠️ Newspaper3k failed, using fallback extraction...")
            text = extract_text_fallback(url)

        if not text:
            return f"⚠️ Could not extract article text from: {url}"

        return summarize_text(text)

    except Exception as e:
        return f"❌ Error processing {url}: {e}"


def search_and_summarize(topic):
    print(f"\n🔍 Searching latest news about: {topic}...\n")

    googlenews = GoogleNews(lang="en", region="IN")
    googlenews.search(topic)
    results = googlenews.result()

    if not results:
        return "❌ No news articles found."

    summaries = []

    for i, article in enumerate(results[:3]):
        title = article.get("title", "Untitled")
        url = article.get("link")

        print(f"📰 {i+1}. {title}")

        if url:
            summary = summarize_url(url)
            summaries.append(
                f"{i+1}. {title}\n"
                f"🔗 Source: {url}\n"
                f"{summary}\n"
            )
        else:
            summaries.append(
                f"{i+1}. {title}\n⚠️ No link available.\n"
            )

    return "\n".join(summaries)



if __name__ == "__main__":
    mode = sys.argv[1]

    if mode == "url":
        url = sys.argv[2]
        print(summarize_url(url))

    elif mode == "search":
        topic = sys.argv[2]
        print(search_and_summarize(topic))

    else:
        text = sys.stdin.read()
        print(summarize_text(text))
