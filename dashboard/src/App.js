import React, { useState, useEffect } from 'react';

const WSS_URL =
  process.env.REACT_APP_WS_URL ||
  'wss://your-api-id.execute-api.your-region.amazonaws.com/prod/';

function SensorDashboard() {
  const [sensorData, setSensorData] = useState({});
  const [connectionStatus, setConnectionStatus] = useState('Connecting...');

  useEffect(() => {
    let socket;
    let reconnectTimer;
    let isMounted = true;

    function connect() {
      socket = new WebSocket(WSS_URL);

      socket.onopen = () => {
        if (!isMounted) return;
        setConnectionStatus('Connected');
      };

      socket.onmessage = (event) => {
        if (!isMounted) return;
        try {
          const data = JSON.parse(event.data);
          setSensorData(data);
        } catch (err) {
          console.error('Failed to parse telemetry JSON payload:', err);
        }
      };

      socket.onclose = () => {
        if (!isMounted) return;
        setConnectionStatus('Disconnected. Reconnecting...');
        reconnectTimer = setTimeout(connect, 2000);
      };

      socket.onerror = (error) => {
        console.error('WebSocket error:', error);
        socket.close();
      };
    }

    connect();

    return () => {
      isMounted = false;
      if (reconnectTimer) clearTimeout(reconnectTimer);
      if (socket) socket.close();
    };
  }, []);

  const isConnected = connectionStatus === 'Connected';

  return (
    <div style={{ maxWidth: 680, margin: '2rem auto', fontFamily: 'system-ui, sans-serif', padding: '0 1rem' }}>
      <h1>Real-Time ESP32 Environmental Telemetry</h1>
      <p style={{ fontWeight: 600, color: isConnected ? '#15803d' : '#b91c1c' }}>
        Status: {connectionStatus}
      </p>
      <hr />
      <h2>Live Sensor Readings</h2>
      <p>
        <strong>DHT11 Temperature:</strong> {sensorData.dht11_temperature ?? '--'} &deg;C
      </p>
      <p>
        <strong>DHT11 Humidity:</strong> {sensorData.dht11_humidity ?? '--'} %
      </p>
      <p>
        <strong>BMP280 Pressure:</strong> {sensorData.bmp280_pressure ?? '--'} hPa
      </p>
      <p>
        <strong>BMP280 Temperature:</strong> {sensorData.bmp280_temperature ?? '--'} &deg;C
      </p>
      <p>
        <strong>Soil Moisture:</strong> {sensorData.soil_moisture ?? '--'} %
      </p>
      <p>
        <strong>UV Intensity:</strong> {sensorData.uv_intensity_volt ?? '--'} V
      </p>
    </div>
  );
}

export default SensorDashboard;
