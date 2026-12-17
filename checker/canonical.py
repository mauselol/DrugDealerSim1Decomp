"""Canonical names for the tracker's solver/model columns (shared by the merge
gate and the dashboard). One model = one leaderboard entry."""


def canon_solver(name):
    return "Nuhhder"


def canon_model(name):
    raw = (name or "").strip()
    low = raw.lower().replace("_", " ").replace("-", " ").replace("/", " ")
    if "muse" in low and "ember" in low:
        return "Muse Ember 1.1"
    if "subq" in low and "savant" in low:
        return "SubQ Savant 1.4"
    if "nemotron" in low and "super" in low:
        return "Nemotron 3.5 Super VL"
    if "nemotron" in low:
        return "Nemotron 3.5"
    if "deepseek" in low:
        return "DeepSeek V4.1 Flash"
    if "iceman" in low:
        return "Iceman Free"
    if "inkling" in low:
        return "Inkling 2 Mini"
    if "qwen" in low:
        return "Qwen 4 35B A3B"
    if "fallout4" in low or "lm studio" in low:
        return "fallout4-decompiler (LM Studio)"
    return raw or "unassigned"
