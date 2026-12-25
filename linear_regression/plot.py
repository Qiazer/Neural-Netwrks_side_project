import pandas as pd
import plotly.graph_objects as go

df = pd.read_csv("data.csv")

fig = go.Figure()
fig.add_trace(go.Scatter(x=df["days"], y=df["close"], mode="markers", name="data"))
# fig.add_trace(go.Scatter(x=df["x"], y=df["predicted"], mode="lines", name="fitted line"))

fig.update_layout(title="Linear regression", xaxis_title="x", yaxis_title="y")
fig.show()