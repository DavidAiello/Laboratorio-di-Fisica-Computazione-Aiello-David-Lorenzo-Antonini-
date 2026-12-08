import matplotlib.pyplot as plt
import numpy as np
p = [0.59,0.30,0.70,0.15,0.90]
for i in range(5):
    s,n_s = np.loadtxt(f"numero_cluster{i}.dat", unpack = True)
    plt.plot(s,n_s, label =f"probabilità = {p[i]}")
plt.xscale("log")
plt.yscale("log")
plt.legend()
plt.xlabel("taglia")
plt.ylabel(r"$n_{s}$ (media cluster)")
plt.show()
