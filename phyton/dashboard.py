import serial
import sqlite3
import time
import pandas as pd
import streamlit as st
import plotly.express as px
from sklearn.linear_model import LinearRegression
import numpy as np

# Conexiune seriala cu ATmega32
ser = serial.Serial('COM3', 9600, timeout=1) 

# === DB setup ===
conn = sqlite3.connect("iot_data.db", check_same_thread=False)
c = conn.cursor()
c.execute("""CREATE TABLE IF NOT EXISTS sensor_data (
                timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,
                temperature REAL,
                humidity REAL
            )""")
conn.commit()

# Colectare date în fundal
def collect_data():
    try:
        line = ser.readline().decode().strip()
        if line.startswith("T:") and "H:" in line:
            parts = line.split(";")
            temp = int(parts[0].split(":")[1])
            hum = int(parts[1].split(":")[1])
            c.execute("INSERT INTO sensor_data (temperature, humidity) VALUES (?, ?)", (temp, hum))
            conn.commit()
            return temp, hum
    except:
        pass
    return None, None

# Streamlit Dashboard 
st.set_page_config(page_title="IoT Smart Irrigation", layout="wide")
st.title("IoT Smart Irrigation Dashboard")

if st.button("Collect new data now"):
    t, h = collect_data()
    if t is not None:
        st.success(f"New data saved: T={t}°C, H={h}%")

df = pd.read_sql_query("SELECT * FROM sensor_data ORDER BY timestamp DESC LIMIT 200", conn)

if not df.empty:
    col1, col2 = st.columns(2)
    with col1:
        fig1 = px.line(df, x="timestamp", y="temperature", title="Temperature (°C)")
        st.plotly_chart(fig1, use_container_width=True)
    with col2:
        fig2 = px.line(df, x="timestamp", y="humidity", title="Humidity (%)")
        st.plotly_chart(fig2, use_container_width=True)

    # AI prediction for water consumption 
    st.subheader("Predicted Water Consumption")
    df["water_used"] = np.where(df["humidity"] < 40, 1, 0)
    if df["water_used"].sum() > 5:
        X = np.arange(len(df)).reshape(-1, 1)
        y = df["water_used"].cumsum()
        model = LinearRegression()
        model.fit(X, y)

        future_X = np.arange(len(df), len(df) + 24).reshape(-1, 1)
        future_y = model.predict(future_X)

        pred_df = pd.DataFrame({
            "time_step": np.arange(len(df), len(df) + 24),
            "Predicted water consumption": future_y
        })

        st.line_chart(pred_df.set_index("time_step"))
        st.success(f"Estimated water consumption in next 24 intervals: {future_y[-1]:.2f} units")
    else:
        st.warning("Not enough data for prediction yet.")
else:
    st.warning("No data available yet. Press the button to collect.")
