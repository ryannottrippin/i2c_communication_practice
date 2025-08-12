from fastapi import FastAPI, Request

app = FastAPI()

@app.post("/data")
async def receive_data(request: Request):
    payload = await request.json()
    print("Received:", payload)
    return {"status": "ok"}