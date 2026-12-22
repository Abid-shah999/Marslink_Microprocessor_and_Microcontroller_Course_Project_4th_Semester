# Marslink Dashboard

A Vercel-ready Mars surface weather and LoRa network dashboard built with Next.js, TypeScript, Supabase Realtime and Recharts.

## Architecture

ESP32 sensor nodes -> LoRa -> Gateway -> HTTPS POST /api/telemetry -> Supabase Postgres -> Supabase Realtime -> Next.js dashboard on Vercel

The LoRa network itself remains local between the hardware nodes. The gateway is the bridge that uploads received packets to the cloud.

## 1. Install

```bash
npm install
npm run dev
```

Open http://localhost:3000

If you do not configure Supabase, the dashboard automatically runs in Demo Simulator mode so the UI and charts can be tested.

## 2. Supabase

Create a Supabase project and run `supabase.sql` in the SQL Editor.

Create `.env.local` from `.env.example` and fill in:

- NEXT_PUBLIC_SUPABASE_URL
- NEXT_PUBLIC_SUPABASE_ANON_KEY
- SUPABASE_SERVICE_ROLE_KEY
- GATEWAY_API_KEY

The service role key must stay server-side and must never be prefixed with `NEXT_PUBLIC_`.

## 3. Real telemetry endpoint

Gateway sends:

```http
POST /api/telemetry
Authorization: Bearer YOUR_GATEWAY_API_KEY
Content-Type: application/json
```

Body:

```json
{
  "node_id": 1,
  "temperature": 24.8,
  "humidity": 15,
  "dust": 12,
  "rssi": -68,
  "snr": 7.2,
  "packet_id": 45
}
```

The API updates the node heartbeat and inserts a sensor reading. Supabase Realtime then pushes the database change to the dashboard.

## 4. Add communication logs from the gateway

Use the Supabase service role only on the server. For a first prototype, extend `/api/telemetry` to also insert into `communication_logs` when the gateway knows the packet route.

## 5. Deploy to Vercel

Push the folder to GitHub, import the repository in Vercel, and add the same environment variables in Vercel Project Settings.

Build command: `npm run build`

No separate Express server is required for this architecture. Next.js Route Handlers provide the HTTPS API endpoint.

## Important hardware architecture

The website cannot directly hear SX1278 LoRa packets. The physical gateway must receive LoRa packets first and then have some Internet connection (Wi-Fi/Ethernet/cellular) to call `/api/telemetry`.

## Demo

The dashboard intentionally includes a Demo Simulator. This lets the team present the UI even before the hardware gateway is connected.
