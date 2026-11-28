import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

data = pd.read_csv("log.csv", index_col=1)
print(data)

temp_hum = data.iloc[:,[7,8]]
print(temp_hum)

temp_hum.plot()
plt.show()

accel = data.iloc[:,[1,2,3]]
accel.plot()
plt.show()