from flask import Flask, request, render_template_string
from datetime import datetime

app = Flask(__name__)

# Lưu log chuyển động trong RAM (đủ cho demo)
logs = []

HTML = """
<!doctype html>
<title>Motion Monitor</title>
<h1>Motion Status: {{ status }}</h1>
<h2>Logs:</h2>
<table border="1" cellpadding="5">
<tr><th>Time</th><th>Sensor</th><th>Status</th></tr>
{% for log in logs %}
<tr>
  <td>{{ log.time }}</td>
  <td>{{ log.sensor }}</td>
  <td>{{ log.status }}</td>
</tr>
{% endfor %}
</table>
"""

@app.route("/")
def index():
    status = "No motion"
    if logs:
        if logs[-1]['status'] == 'motion':
            status = "Motion detected"
    return render_template_string(HTML, status=status, logs=logs)

@app.route("/api/motion", methods=["POST"])
def motion():
    data = request.get_json()
    t = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    logs.append({
        "time": t,
        "sensor": data.get("sensor_id", "unknown"),
        "status": data.get("status", "unknown")
    })
    print("Motion from:", data)
    return {"result": "ok", "time": t}, 200

if __name__ == "__main__":
    # debug=True cho tiện dev (tự reload khi sửa code)
    app.run(host="0.0.0.0", port=5000, debug=True)
