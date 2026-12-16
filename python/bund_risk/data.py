"""Load the raw Bundesbank CSV files into pandas."""

from pathlib import Path

import pandas as pd

DEFAULT_PARAMS_PATH = Path("data/raw/params.csv")

# Bundesbank parameter code -> column name
PARAM_NAMES = {
    "B0": "b0",
    "B1": "b1",
    "B2": "b2",
    "B3": "b3",
    "T1": "tau1",
    "T2": "tau2",
}


def load_params(path: Path = DEFAULT_PARAMS_PATH) -> pd.DataFrame:
    """Return daily Svensson parameters, one row per business day.

    Columns are b0, b1, b2, b3 (in percent) and tau1, tau2 (in years). The
    curve they describe gives annually compounded zero rates in percent.
    """
    # utf-8-sig strips the byte-order mark. Everything is read as text because
    # metadata rows sit between the header and the first date.
    raw = pd.read_csv(path, index_col=0, dtype=str, encoding="utf-8-sig")

    # Keep the dated rows, and drop the _FLAGS column that follows each series.
    is_date = raw.index.str.fullmatch(r"\d{4}-\d{2}-\d{2}", na=False)
    is_value = ~raw.columns.str.endswith("_FLAGS")
    params = raw.loc[is_date, is_value]

    # The parameter code is the fifth field: BBSIS.D.I.ZST.B0.EUR...
    params.columns = [PARAM_NAMES[key.split(".")[4]] for key in params.columns]
    params = params[list(PARAM_NAMES.values())]
    params.index = pd.to_datetime(params.index, format="%Y-%m-%d").rename("date")

    # "." marks a day with no data, such as a weekend or holiday.
    params = params.replace(".", float("nan")).astype(float).dropna(how="all")

    if params.isna().any(axis=None):
        raise ValueError(f"{path} has days with only some of the parameters")
    return params
