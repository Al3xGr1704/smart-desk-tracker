import sqlite3
from datetime import datetime

DB_PATH = "desk_tracker.db"


def get_connection():
    conn = sqlite3.connect(DB_PATH)
    conn.row_factory = sqlite3.Row  # lets us access columns by name
    return conn


def init_db():
    conn = get_connection()
    conn.execute("""
        CREATE TABLE IF NOT EXISTS events (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            status TEXT NOT NULL,
            distance_cm REAL NOT NULL,
            timestamp TEXT NOT NULL
        )
    """)
    conn.commit()
    conn.close()


def save_event(status: str, distance_cm: float):
    timestamp = datetime.now().isoformat()
    conn = get_connection()
    cursor = conn.execute(
        "INSERT INTO events (status, distance_cm, timestamp) VALUES (?, ?, ?)",
        (status, distance_cm, timestamp),
    )
    conn.commit()
    event_id = cursor.lastrowid
    conn.close()
    return {
        "id": event_id,
        "status": status,
        "distance_cm": distance_cm,
        "timestamp": timestamp,
    }


def get_all_events():
    conn = get_connection()
    rows = conn.execute(
        "SELECT id, status, distance_cm, timestamp FROM events ORDER BY id DESC"
    ).fetchall()
    conn.close()
    return [dict(row) for row in rows]