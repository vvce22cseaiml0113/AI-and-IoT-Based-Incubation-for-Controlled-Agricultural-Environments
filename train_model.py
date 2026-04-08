import pandas as pd
from sklearn.tree import DecisionTreeClassifier, export_text

# Load data
data = pd.read_csv("sensor_data.csv")

X = data[['soil','temp','humidity','hour']]
y_pump = data['pump']
y_fans = data['fans']
y_light = data['light']

# Train models
pump_model = DecisionTreeClassifier(max_depth=3).fit(X, y_pump)
fans_model = DecisionTreeClassifier(max_depth=3).fit(X, y_fans)
light_model = DecisionTreeClassifier(max_depth=3).fit(X, y_light)

# Export rules
print("Pump rules:\n", export_text(pump_model, feature_names=list(X.columns)))
print("Fan rules:\n", export_text(fans_model, feature_names=list(X.columns)))
print("Light rules:\n", export_text(light_model, feature_names=list(X.columns)))