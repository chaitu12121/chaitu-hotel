# Smart Hostel Management System

Full stack hostel management application with a C++ backend using Drogon, MongoDB Atlas persistence, JWT-based admin authentication, and a React dashboard frontend.

## Project structure

```text
hostel-management-system/
|-- backend/
|   |-- config/
|   |-- controllers/
|   |-- db/
|   |-- filters/
|   |-- models/
|   |-- services/
|   |-- .env.example
|   |-- CMakeLists.txt
|   `-- main.cpp
|-- frontend/
|   |-- src/
|   |-- .env.example
|   |-- package.json
|   `-- vite.config.js
|-- postman/
|   `-- Smart-Hostel-Management.postman_collection.json
`-- README.md
```

## Step 1. Backend setup

The backend is organized around Drogon controllers, service classes, and a Mongo repository layer.

- `controllers/` contains REST endpoints.
- `services/` contains business logic for auth, students, rooms, allocations, fees, and dashboard analytics.
- `db/` contains MongoDB Atlas connectivity and persistence logic.
- `filters/` contains the JWT filter that protects every route except `/login`.
- `models/` contains simple data structures used across the project.

### Backend prerequisites

- C++17 compiler
- CMake
- Drogon
- MongoDB C++ driver (`mongocxx` and `bsoncxx`)
- OpenSSL
- `nlohmann/json`

### Windows setup with vcpkg

```powershell
vcpkg install drogon:x64-windows mongo-cxx-driver:x64-windows openssl:x64-windows nlohmann-json:x64-windows
cmake -S backend -B backend/build -DCMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build backend/build --config Release
```

### Backend environment

Copy `backend/.env.example` values into your environment or deployment panel.

- `MONGODB_URI` should point to your MongoDB Atlas cluster.
- `ADMIN_EMAIL` and `ADMIN_PASSWORD` seed the first admin user automatically.
- `JWT_SECRET` must be replaced with a long random string in real deployment.
- For local development, the backend also works with `mongodb://127.0.0.1:27017`.
- The backend now auto-loads a local `backend/.env` file if present.

## Step 2. REST APIs

### Auth

- `POST /login`

### Students

- `POST /addStudent`
- `GET /students`
- `PUT /updateStudent/:id`
- `DELETE /deleteStudent/:id`

### Rooms

- `POST /addRoom`
- `GET /rooms`

### Allocation

- `POST /allocateRoom`

### Fees

- `POST /addFee`
- `GET /fees`

### Dashboard

- `GET /dashboard`

All responses use JSON in the form:

```json
{
  "success": true,
  "message": "Human readable status",
  "data": {}
}
```

## Step 3. Database layer

MongoDB Atlas is used as the persistent database. The repository layer automatically creates useful indexes:

- unique admin email
- unique student email
- unique room number
- fee index by student id

Key document fields:

- Students: `id`, `name`, `email`, `phone`, `course`, `year`, `room_id`
- Rooms: `room_id`, `room_number`, `capacity`, `occupied`, `type`
- Fees: `id`, `student_id`, `amount`, `due_date`, `status`

Room allocation prevents over-allocation by atomically incrementing occupancy only when `occupied < capacity`.

## Step 4. Authentication

Authentication uses:

- seeded admin login
- PBKDF2 password hashing with OpenSSL
- custom HS256 JWT generation and verification
- Drogon `JwtFilter` on protected routes

Frontend and Postman requests should send:

```http
Authorization: Bearer <token>
```

## Step 5. Frontend

The frontend is a Vite + React application with:

- login page
- protected admin routes
- dashboard with Chart.js
- student management page
- room management and allocation page
- fees management page
- Axios-based API integration

### Frontend setup

```powershell
cd frontend
npm install
npm run dev
```

Create a `.env` file from `frontend/.env.example`:

```env
VITE_API_BASE_URL=http://localhost:8080
```

## Step 6. Run locally

### Backend

```powershell
cd backend
cmake -S . -B build
cmake --build build --config Release
./build/Release/hostel_backend.exe
```

Or on this machine, run:

```powershell
backend\run-local.cmd
```

On Linux or macOS:

```bash
cd backend
cmake -S . -B build
cmake --build build -j
./build/hostel_backend
```

### Frontend

```powershell
cd frontend
npm install
npm run dev
```

Or on this machine, run:

```powershell
frontend\run-local.cmd
```

## Deployment

### Backend on Render or Railway

- Set the root directory to `backend`
- Install Drogon, MongoDB C++ driver, OpenSSL, and compiler tooling in the environment
- Build command:

```bash
cmake -S . -B build && cmake --build build -j
```

- Start command:

```bash
./build/hostel_backend
```

### Frontend on Vercel

- Root directory: `frontend`
- Install command: `npm install`
- Build command: `npm run build`
- Output directory: `dist`
- Environment variable: `VITE_API_BASE_URL=<your-backend-url>`

## Postman

Import `postman/Smart-Hostel-Management.postman_collection.json` into Postman.

Suggested flow:

1. Run `Login`.
2. Copy the JWT token from the response into the `token` collection variable.
3. Call the protected APIs.

## Notes

- The backend seeds a default admin only if that email does not already exist.
- Fees analytics treat only `paid` fees as collected revenue.
- The frontend production build was verified successfully with `npm.cmd run build`.
- The backend was compiled successfully on this machine with CMake, Visual Studio Build Tools, and vcpkg-managed dependencies.
