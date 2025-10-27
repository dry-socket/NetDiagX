import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv("build/latency_log.csv")
df.plot(
    x="timestamp_ms",
    y="latency_ms",
    title="Packet Latency (ms)",
    xlabel="Timestamp (ms)",
    ylabel="Latency (ms)",
    legend=False,
    figsize=(10, 5)
)

plt.grid(True)
# plt.show()
plt.savefig("latency_plot.png")
print("Saved plot → latency_plot.png")