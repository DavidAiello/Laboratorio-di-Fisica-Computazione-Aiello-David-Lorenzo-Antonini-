import matplotlib.pyplot as plt
import numpy as np

cluster = np.loadtxt("griglia.txt", unpack = True)


plt.imshow(cluster, cmap = "tab20")
plt.show()

