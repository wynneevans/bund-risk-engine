"""Download the raw Bundesbank term structure data.

Run from the repository root:

    python -m bund_risk.download [--dest data/raw] [--force]

Source: Deutsche Bundesbank, daily term structure of interest rates on listed
Federal securities (Svensson method).
"""

import argparse
import shutil
import urllib.request
from pathlib import Path

BASE_URL = "https://api.statistiken.bundesbank.de/rest/data/BBSIS"
DEFAULT_DEST = Path("data/raw")
TIMEOUT_SECONDS = 120

# In a series key, "+" selects several codes and an empty field (the ".." in
# the yield keys) selects every maturity.
FILENAME_TO_SERIES_KEY = {
    # Svensson parameters: beta0-beta3, tau1, tau2
    "params.csv": "D.I.ZST.B0+B1+B2+B3+T1+T2.EUR.S1311.B.A604._Z.R.A.A._Z._Z.A",
    # Zero-coupon yields
    "zeros.csv": "D.I.ZST.ZI.EUR.S1311.B.A604..R.A.A._Z._Z.A",
    # Par yields (annual coupon)
    "par.csv": "D.I.ZAR.ZI.EUR.S1311.B.A604..R.A.A._Z._Z.A",
}


def download_file(url: str, path: Path) -> None:
    """Download url to path, leaving any existing file intact on failure."""
    tmp_path = path.with_name(path.name + ".part")
    try:
        with urllib.request.urlopen(url, timeout=TIMEOUT_SECONDS) as response:
            with tmp_path.open("wb") as file:
                shutil.copyfileobj(response, file)
        tmp_path.replace(path)
    finally:
        tmp_path.unlink(missing_ok=True)


def download_all(dest: Path = DEFAULT_DEST, force: bool = False) -> None:
    """Download every raw file into dest, skipping existing ones unless force."""
    dest.mkdir(parents=True, exist_ok=True)
    for filename, series_key in FILENAME_TO_SERIES_KEY.items():
        path = dest / filename
        if path.exists() and not force:
            print(f"{path} already exists, skipping (use --force to refresh)")
            continue
        print(f"Downloading {path}")
        download_file(f"{BASE_URL}/{series_key}?format=csv&lang=en", path)


def main() -> None:
    parser = argparse.ArgumentParser(description="Download raw Bundesbank data.")
    parser.add_argument("--dest", type=Path, default=DEFAULT_DEST)
    parser.add_argument("--force", action="store_true", help="refresh existing files")
    args = parser.parse_args()
    download_all(args.dest, args.force)


if __name__ == "__main__":
    main()
