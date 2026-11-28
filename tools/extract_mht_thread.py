"""Extract post text from saved Proboards MHT thread pages."""
import argparse
import html as html_module
import json
import re
from email import policy
from email.parser import BytesParser
from html.parser import HTMLParser
from pathlib import Path


class TextExtractor(HTMLParser):
    def __init__(self):
        super().__init__(convert_charrefs=True)
        self.parts = []

    def handle_starttag(self, tag, attrs):
        if tag in {"br", "p", "div", "tr", "table", "li", "h1", "h2", "h3"}:
            self.parts.append("\n")
        if tag == "img":
            attrs = dict(attrs)
            alt = attrs.get("alt")
            if alt and "avatar" not in alt.lower():
                self.parts.append(f"[image: {alt}]")

    def handle_endtag(self, tag):
        if tag in {"p", "div", "tr", "table", "li", "h1", "h2", "h3", "article"}:
            self.parts.append("\n")

    def handle_data(self, data):
        self.parts.append(data)

    def text(self):
        text = "".join(self.parts)
        text = html_module.unescape(text)
        lines = [re.sub(r"[ \t\r\f\v]+", " ", line).strip() for line in text.split("\n")]
        lines = [line for line in lines if line]
        return "\n".join(lines)


def html_text(fragment):
    parser = TextExtractor()
    parser.feed(fragment)
    parser.close()
    return parser.text()


def html_from_mht(path):
    message = BytesParser(policy=policy.default).parsebytes(path.read_bytes())
    for part in message.walk():
        if part.get_content_type() == "text/html":
            return part.get_content(), part.get("Content-Location", "")
    raise ValueError(f"no HTML part in {path}")


def first_text(pattern, source):
    match = re.search(pattern, source, re.IGNORECASE | re.DOTALL)
    return match.group(1) if match else ""


def clean_author(value):
    return html_module.unescape(re.sub(r"<[^>]+>", "", value)).strip().lstrip("@")


def extract_posts(page_html, location):
    posts = []
    chunks = re.split(r'(?=<tr id="post-)', page_html)
    for chunk in chunks:
        post_id = first_text(r'<tr id="post-(\d+)"', chunk)
        if not post_id:
            continue
        user_match = re.search(r'title="@([^"]+)" href="https://gpmplanet\.proboards\.com/user/[^"]+"', chunk)
        if not user_match:
            user_match = re.search(r'class="[^"]*user-link[^"]*"[^>]*>(.*?)</a>', chunk, re.IGNORECASE | re.DOTALL)
        author = clean_author(user_match.group(1)) if user_match else ""
        abbr_match = re.search(r'<abbr\b[^>]*class="o-timestamp time"[^>]*>', chunk, re.IGNORECASE)
        timestamp = first_text(r'title="([^"]+)"', abbr_match.group(0)) if abbr_match else ""
        message_html = first_text(r'<div class="message">(.*)</div>\s*</article>', chunk)
        message = html_text(message_html)
        links = sorted(set(html_module.unescape(link) for link in re.findall(r'href="([^"]+)"', message_html)))
        posts.append({
            "post_id": int(post_id),
            "author": author,
            "timestamp": html_module.unescape(timestamp),
            "message": message,
            "links": links,
            "page": location,
        })
    return posts


def write_markdown(posts, output):
    lines = ["# Extracted GPM Planet thread posts", ""]
    for post in sorted(posts, key=lambda row: row["post_id"]):
        lines.append(f"## Post {post['post_id']} — {post['author']} — {post['timestamp']}")
        lines.append("")
        lines.append(post["message"])
        if post["links"]:
            lines.append("")
            lines.append("Links:")
            for link in post["links"]:
                lines.append(f"- {link}")
        lines.append("")
    output.write_text("\n".join(lines), encoding="utf-8")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("mht", type=Path, nargs="+")
    parser.add_argument("--output-dir", type=Path, default=Path("analysis/reports/community"))
    args = parser.parse_args()
    args.output_dir.mkdir(parents=True, exist_ok=True)
    all_posts = []
    for path in args.mht:
        page_html, location = html_from_mht(path)
        posts = extract_posts(page_html, location)
        page = first_text(r"[?&]page=(\d+)", location) or "unknown"
        write_markdown(posts, args.output_dir / f"gpm-planet-thread-page{page}.md")
        print(f"{path.name}: extracted {len(posts)} posts from page {page}")
        all_posts.extend(posts)
    unique = {post["post_id"]: post for post in all_posts}
    ordered = [unique[key] for key in sorted(unique)]
    write_markdown(ordered, args.output_dir / "gpm-planet-thread-combined.md")
    (args.output_dir / "gpm-planet-thread-posts.json").write_text(json.dumps(ordered, indent=2, ensure_ascii=False), encoding="utf-8")
    print(f"combined: {len(ordered)} unique posts")


if __name__ == "__main__":
    main()
