import { useEffect, useState } from 'react';
import { allocateRoom, createRoom, fetchRooms, fetchStudents, getRequestErrorMessage } from '../services/api';

const defaultRoomForm = {
  room_number: '',
  capacity: 1,
  type: 'AC',
};

const defaultAllocationForm = {
  student_id: '',
  room_id: '',
};

export default function RoomsPage() {
  const [rooms, setRooms] = useState([]);
  const [students, setStudents] = useState([]);
  const [roomForm, setRoomForm] = useState(defaultRoomForm);
  const [allocationForm, setAllocationForm] = useState(defaultAllocationForm);
  const [message, setMessage] = useState('');
  const [error, setError] = useState('');

  useEffect(() => {
    loadData();
  }, []);

  async function loadData() {
    try {
      const [roomData, studentData] = await Promise.all([fetchRooms(), fetchStudents()]);
      setRooms(roomData);
      setStudents(studentData);
    } catch (requestError) {
      setError(getRequestErrorMessage(requestError, 'Unable to fetch rooms and students.'));
    }
  }

  function updateRoomField(fieldName, value) {
    setRoomForm((currentForm) => ({
      ...currentForm,
      [fieldName]: fieldName === 'capacity' ? Number(value) : value,
    }));
  }

  function updateAllocationField(fieldName, value) {
    setAllocationForm((currentForm) => ({
      ...currentForm,
      [fieldName]: value,
    }));
  }

  async function handleAddRoom(event) {
    event.preventDefault();
    setMessage('');
    setError('');

    try {
      await createRoom(roomForm);
      setRoomForm(defaultRoomForm);
      setMessage('Room added successfully.');
      await loadData();
    } catch (requestError) {
      setError(getRequestErrorMessage(requestError, 'Unable to add room.'));
    }
  }

  async function handleAllocateRoom(event) {
    event.preventDefault();
    setMessage('');
    setError('');

    try {
      await allocateRoom(allocationForm);
      setAllocationForm(defaultAllocationForm);
      setMessage('Room allocated successfully.');
      await loadData();
    } catch (requestError) {
      setError(getRequestErrorMessage(requestError, 'Unable to allocate room.'));
    }
  }

  const availableStudents = students.filter((student) => !student.room_id);
  const availableRooms = rooms.filter((room) => room.available > 0);

  return (
    <div className="page-stack">
      {message ? <div className="notice success">{message}</div> : null}
      {error ? <div className="notice error">{error}</div> : null}

      <section className="split-layout">
        <form className="form-card" onSubmit={handleAddRoom}>
          <div className="card-head">
            <h3>Add room</h3>
            <span>Capture room capacity and AC / Non-AC type.</span>
          </div>
          <div className="form-grid">
            <label>
              <span>Room number</span>
              <input
                value={roomForm.room_number}
                onChange={(event) => updateRoomField('room_number', event.target.value)}
                required
              />
            </label>
            <label>
              <span>Capacity</span>
              <input
                type="number"
                min="1"
                value={roomForm.capacity}
                onChange={(event) => updateRoomField('capacity', event.target.value)}
                required
              />
            </label>
            <label>
              <span>Type</span>
              <select value={roomForm.type} onChange={(event) => updateRoomField('type', event.target.value)}>
                <option value="AC">AC</option>
                <option value="Non-AC">Non-AC</option>
              </select>
            </label>
          </div>
          <button className="primary-button" type="submit">
            Add room
          </button>
        </form>

        <form className="form-card" onSubmit={handleAllocateRoom}>
          <div className="card-head">
            <h3>Allocate room</h3>
            <span>Only unassigned students and rooms with free beds are selectable.</span>
          </div>
          <div className="form-grid single-column">
            <label>
              <span>Student</span>
              <select
                value={allocationForm.student_id}
                onChange={(event) => updateAllocationField('student_id', event.target.value)}
                required
              >
                <option value="">Select student</option>
                {availableStudents.map((student) => (
                  <option key={student.id} value={student.id}>
                    {student.name} ({student.course})
                  </option>
                ))}
              </select>
            </label>

            <label>
              <span>Room</span>
              <select
                value={allocationForm.room_id}
                onChange={(event) => updateAllocationField('room_id', event.target.value)}
                required
              >
                <option value="">Select room</option>
                {availableRooms.map((room) => (
                  <option key={room.room_id} value={room.room_id}>
                    {room.room_number} | {room.type} | {room.available} bed(s) free
                  </option>
                ))}
              </select>
            </label>
          </div>
          <button className="primary-button" type="submit">
            Allocate room
          </button>
        </form>
      </section>

      <article className="table-card">
        <div className="card-head">
          <h3>Room inventory</h3>
          <span>Track occupancy and remaining capacity in real time.</span>
        </div>
        <div className="table-wrapper">
          <table>
            <thead>
              <tr>
                <th>Room number</th>
                <th>Type</th>
                <th>Capacity</th>
                <th>Occupied</th>
                <th>Available</th>
              </tr>
            </thead>
            <tbody>
              {rooms.length ? (
                rooms.map((room) => (
                  <tr key={room.room_id}>
                    <td>{room.room_number}</td>
                    <td>{room.type}</td>
                    <td>{room.capacity}</td>
                    <td>{room.occupied}</td>
                    <td>{room.available}</td>
                  </tr>
                ))
              ) : (
                <tr>
                  <td colSpan="5" className="empty-state">
                    No rooms available yet.
                  </td>
                </tr>
              )}
            </tbody>
          </table>
        </div>
      </article>
    </div>
  );
}
