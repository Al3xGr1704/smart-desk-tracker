from fastapi import FastAPI
from fastapi.responses import FileResponse
from pydantic import BaseModel
import database

app = FastAPI(title="Smart Desk Tracker API")

# Create the database and table on startup
database.init_db()


class DeskEvent(BaseModel):
    status: str        # "present" or "away"
    distance_cm: float # measured distance in cm


@app.get("/")
def root():
    return {"message": "Smart Desk Tracker API is running!"}


@app.get("/dashboard")
def dashboard():
    return FileResponse("dashboard.html")


@app.post("/event")
def create_event(event: DeskEvent):
    record = database.save_event(event.status, event.distance_cm)
    return {"saved": True, "data": record}


@app.get("/events")
def list_events():
    return database.get_all_events()
