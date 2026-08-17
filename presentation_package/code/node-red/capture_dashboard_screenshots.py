from pathlib import Path
import os
import sys


DEFAULT_URL = "http://localhost:3000"
VIEWPORT = {"width": 1920, "height": 1080}


def main() -> int:
    url = os.environ.get("GRAFANA_URL", DEFAULT_URL)
    root = Path(__file__).resolve().parents[1]
    output_path = root / "presentation" / "assets" / "slide5_grafana_dashboard.png"
    output_path.parent.mkdir(parents=True, exist_ok=True)

    try:
        from playwright.sync_api import Error, TimeoutError, sync_playwright
    except ModuleNotFoundError:
        print(
            "Screenshot failed: Python package 'playwright' is not installed.",
            file=sys.stderr,
        )
        return 2

    try:
        with sync_playwright() as playwright:
            browser = playwright.chromium.launch()
            page = browser.new_page(viewport=VIEWPORT, device_scale_factor=1)
            page.goto(url, wait_until="domcontentloaded", timeout=30_000)
            try:
                page.wait_for_load_state("networkidle", timeout=10_000)
            except TimeoutError:
                pass
            page.screenshot(path=str(output_path), full_page=False)
            browser.close()
    except (Error, TimeoutError) as exc:
        print(f"Screenshot failed for {url}: {exc}", file=sys.stderr)
        return 1

    print(f"Screenshot saved: {output_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
