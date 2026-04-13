import axios from 'axios';

const apiBaseUrl = import.meta.env.VITE_API_BASE_URL || 'http://localhost:8080';

const api = axios.create({
  baseURL: apiBaseUrl,
  headers: {
    'Content-Type': 'application/json',
  },
});

api.interceptors.request.use((config) => {
  const token = localStorage.getItem('smart_hostel_token');
  if (token) {
    config.headers.Authorization = `Bearer ${token}`;
  }
  return config;
});

async function unwrap(requestPromise) {
  const response = await requestPromise;
  return response.data.data;
}

export function getRequestErrorMessage(requestError, fallbackMessage) {
  if (!requestError.response && requestError.message) {
    return `Network error. Check that the frontend is open on localhost/127.0.0.1 and the backend is running at ${apiBaseUrl}.`;
  }

  return requestError.response?.data?.message || requestError.message || fallbackMessage;
}

export function loginRequest(payload) {
  return unwrap(api.post('/login', payload));
}

export function fetchDashboard() {
  return unwrap(api.get('/dashboard'));
}

export function fetchStudents() {
  return unwrap(api.get('/students'));
}

export function createStudent(payload) {
  return unwrap(api.post('/addStudent', payload));
}

export function updateStudent(studentId, payload) {
  return unwrap(api.put(`/updateStudent/${studentId}`, payload));
}

export function deleteStudent(studentId) {
  return unwrap(api.delete(`/deleteStudent/${studentId}`));
}

export function fetchRooms() {
  return unwrap(api.get('/rooms'));
}

export function createRoom(payload) {
  return unwrap(api.post('/addRoom', payload));
}

export function allocateRoom(payload) {
  return unwrap(api.post('/allocateRoom', payload));
}

export function fetchFees() {
  return unwrap(api.get('/fees'));
}

export function createFee(payload) {
  return unwrap(api.post('/addFee', payload));
}
