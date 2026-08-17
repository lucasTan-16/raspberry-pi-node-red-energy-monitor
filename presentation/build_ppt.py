from pathlib import Path

from pptx import Presentation
from pptx.dml.color import RGBColor
from pptx.enum.shapes import MSO_SHAPE
from pptx.enum.text import MSO_ANCHOR, PP_ALIGN
from pptx.util import Inches, Pt


OUTPUT = Path(__file__).resolve().parent / "IoT_Monitoring_2m30_Presentation.pptx"


SLIDES = [
    {
        "title": "Raspberry Pi + Node-RED Energy Monitor",
        "bullets": [
            "Standalone IoT-style dashboard hosted in Node-RED.",
            "Uses NESO Carbon Intensity API as the live data source.",
            "Monitors current carbon intensity, generation mix, and 24h forecast.",
            "Converts grid data into low-carbon energy decisions.",
        ],
        "evidence": "Insert screenshot: dashboard landing page or architecture overview.",
        "notes": (
            "Introduce the project as a low-carbon energy monitoring system. Emphasize that it "
            "demonstrates an IoT pipeline through a public cloud data source, even without extra "
            "physical sensors."
        ),
    },
    {
        "title": "Architecture and Communication",
        "bullets": [
            "Raspberry Pi hosts the Node-RED runtime and Dashboard 2.0.",
            "Flow sends HTTPS REST GET requests to /intensity, /generation, and /intensity/{from}/fw24h.",
            "Refresh runs every 10 minutes, with manual refresh available.",
            "System records HTTP status, latency, record count, and last update time.",
            "Alerts appear when API data is missing or unavailable.",
        ],
        "evidence": "Insert screenshot: architecture panel or communication status table.",
        "notes": (
            "Walk through one refresh cycle from Raspberry Pi to NESO API, then back through "
            "Node-RED processing and into the dashboard. Point out that communication evidence "
            "is displayed, not hidden."
        ),
    },
    {
        "title": "Data Repurposing Logic",
        "bullets": [
            "Classifies carbon-risk level from current gCO2/kWh.",
            "Calculates a low-carbon index from 0 to 100.",
            "Derives renewable share and total low-carbon supply.",
            "Finds the best flexible-load window in the next 24 hours.",
            "Estimates CO2 saving per shifted kWh and recommends run, delay, or monitor.",
        ],
        "evidence": "Insert screenshot: processing logic panel, debug output, or decision support data.",
        "notes": (
            "Present this slide as the main coursework contribution. The system does not only "
            "display raw API values; it transforms them into decision-oriented metrics."
        ),
    },
    {
        "title": "Dashboard Monitoring",
        "bullets": [
            "Current Metrics page shows carbon intensity, risk, and low-carbon index.",
            "Forecast page visualizes the next 24 hours of intensity data.",
            "Generation Mix page separates renewable, low-carbon, fossil, and other sources.",
            "Decision Support page highlights the best window and recommendation.",
            "Evidence page supports testing with raw data and communication details.",
        ],
        "evidence": "Insert screenshot: dashboard pages, gauges, forecast chart, or generation mix table.",
        "notes": (
            "Describe the dashboard as a monitoring console. Connect each page to the rubric: "
            "system architecture, data communication, processing, visualization, and evidence."
        ),
    },
    {
        "title": "AI Coach, Eco Quest, and Chatbot",
        "bullets": [
            "AI Coach calculates anomaly score, shift probability, risk probability, and confidence.",
            "Fixed-weight neural network runs inside Node-RED Function nodes.",
            "Eco Quest compares appliance load size with the cleanest forecast window.",
            "Login-gated chatbot explains current metrics and low-carbon decisions.",
            "Project fallback keeps chatbot answers usable if the local model is unavailable.",
        ],
        "evidence": "Insert screenshot: AI Coach page, Eco Quest planner, or chatbot login/chat panel.",
        "notes": (
            "Explain how the project adds user-facing intelligence without depending on heavy "
            "cloud AI. Keep the focus on how AI outputs support the energy decision rather than "
            "replacing the dashboard metrics."
        ),
    },
    {
        "title": "Results, Tests, and Limits",
        "bullets": [
            "Demonstrates end-to-end IoT monitoring from data source to dashboard.",
            "Tests should confirm refresh, API status, charts, recommendations, alerts, and debug output.",
            "Login, chatbot fallback, Eco Quest, and profile/logout should also be checked.",
            "Limits include public API dependency, network availability, and demo-level authentication.",
            "Future work could add physical power sensors and production Node-RED authentication.",
        ],
        "evidence": "Insert screenshot: evidence checklist, successful refresh, or final dashboard state.",
        "notes": (
            "Close by linking the result back to the project goal: raw grid data becomes actionable "
            "energy guidance. Mention limitations honestly and show how the design can be extended."
        ),
    },
]


COLORS = {
    "bg": RGBColor(248, 250, 252),
    "title": RGBColor(16, 24, 40),
    "body": RGBColor(30, 41, 59),
    "muted": RGBColor(71, 85, 105),
    "green": RGBColor(20, 128, 92),
    "teal": RGBColor(13, 148, 136),
    "amber": RGBColor(217, 119, 6),
    "box_fill": RGBColor(239, 253, 244),
    "box_line": RGBColor(20, 184, 166),
    "footer": RGBColor(100, 116, 139),
}


def add_textbox(slide, text, left, top, width, height, font_size=20, color=None, bold=False):
    box = slide.shapes.add_textbox(left, top, width, height)
    frame = box.text_frame
    frame.clear()
    frame.margin_left = Inches(0.02)
    frame.margin_right = Inches(0.02)
    frame.margin_top = Inches(0.02)
    frame.margin_bottom = Inches(0.02)
    frame.word_wrap = True
    frame.vertical_anchor = MSO_ANCHOR.TOP
    paragraph = frame.paragraphs[0]
    paragraph.text = text
    paragraph.font.size = Pt(font_size)
    paragraph.font.bold = bold
    paragraph.font.color.rgb = color or COLORS["body"]
    return box


def add_bullets(slide, bullets):
    box = slide.shapes.add_textbox(Inches(0.82), Inches(1.35), Inches(6.55), Inches(4.2))
    frame = box.text_frame
    frame.clear()
    frame.margin_left = Inches(0.05)
    frame.margin_right = Inches(0.05)
    frame.word_wrap = True

    for index, item in enumerate(bullets):
        paragraph = frame.paragraphs[0] if index == 0 else frame.add_paragraph()
        paragraph.text = item
        paragraph.level = 0
        paragraph.font.size = Pt(21)
        paragraph.font.color.rgb = COLORS["body"]
        paragraph.space_after = Pt(9)
    return box


def add_evidence_placeholder(slide, text):
    shape = slide.shapes.add_shape(
        MSO_SHAPE.ROUNDED_RECTANGLE,
        Inches(7.7),
        Inches(1.35),
        Inches(4.72),
        Inches(3.9),
    )
    shape.fill.solid()
    shape.fill.fore_color.rgb = COLORS["box_fill"]
    shape.line.color.rgb = COLORS["box_line"]
    shape.line.width = Pt(2)

    frame = shape.text_frame
    frame.clear()
    frame.word_wrap = True
    frame.margin_left = Inches(0.25)
    frame.margin_right = Inches(0.25)
    frame.margin_top = Inches(0.22)
    frame.margin_bottom = Inches(0.2)
    frame.vertical_anchor = MSO_ANCHOR.MIDDLE

    heading = frame.paragraphs[0]
    heading.text = "Recommended evidence screenshot"
    heading.alignment = PP_ALIGN.CENTER
    heading.font.size = Pt(15)
    heading.font.bold = True
    heading.font.color.rgb = COLORS["green"]

    body = frame.add_paragraph()
    body.text = text
    body.alignment = PP_ALIGN.CENTER
    body.font.size = Pt(16)
    body.font.color.rgb = COLORS["muted"]
    body.space_before = Pt(14)

    hint = frame.add_paragraph()
    hint.text = "Placeholder only - no external image inserted"
    hint.alignment = PP_ALIGN.CENTER
    hint.font.size = Pt(11)
    hint.font.italic = True
    hint.font.color.rgb = COLORS["footer"]
    hint.space_before = Pt(14)
    return shape


def add_footer(slide, slide_number, total_slides):
    add_textbox(
        slide,
        f"Raspberry Pi + Node-RED Energy Monitor | {slide_number}/{total_slides}",
        Inches(0.82),
        Inches(6.92),
        Inches(11.5),
        Inches(0.22),
        font_size=10,
        color=COLORS["footer"],
    )


def add_notes(slide, notes):
    notes_frame = slide.notes_slide.notes_text_frame
    notes_frame.clear()
    notes_frame.text = notes


def build_deck():
    prs = Presentation()
    prs.slide_width = Inches(13.333)
    prs.slide_height = Inches(7.5)
    blank_layout = prs.slide_layouts[6]

    for index, item in enumerate(SLIDES, start=1):
        slide = prs.slides.add_slide(blank_layout)

        background = slide.background.fill
        background.solid()
        background.fore_color.rgb = COLORS["bg"]

        top_bar = slide.shapes.add_shape(MSO_SHAPE.RECTANGLE, 0, 0, Inches(13.333), Inches(0.16))
        top_bar.fill.solid()
        top_bar.fill.fore_color.rgb = COLORS["teal"]
        top_bar.line.fill.background()

        marker = slide.shapes.add_shape(MSO_SHAPE.RECTANGLE, Inches(0.82), Inches(0.52), Inches(0.12), Inches(0.58))
        marker.fill.solid()
        marker.fill.fore_color.rgb = COLORS["amber"] if index in (3, 5) else COLORS["green"]
        marker.line.fill.background()

        add_textbox(
            slide,
            item["title"],
            Inches(1.02),
            Inches(0.5),
            Inches(11.6),
            Inches(0.62),
            font_size=29,
            color=COLORS["title"],
            bold=True,
        )
        add_bullets(slide, item["bullets"])
        add_evidence_placeholder(slide, item["evidence"])
        add_footer(slide, index, len(SLIDES))
        add_notes(slide, item["notes"])

    prs.save(OUTPUT)
    return OUTPUT


if __name__ == "__main__":
    generated_path = build_deck()
    print(f"Generated {generated_path}")
