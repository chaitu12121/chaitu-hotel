import {
  ArcElement,
  BarElement,
  CategoryScale,
  Chart as ChartJS,
  Legend,
  LinearScale,
  Tooltip,
} from 'chart.js';
import { useEffect, useState } from 'react';
import { Bar, Doughnut } from 'react-chartjs-2';
import StatCard from '../components/StatCard';
import { fetchDashboard, getRequestErrorMessage } from '../services/api';

ChartJS.register(CategoryScale, LinearScale, BarElement, ArcElement, Tooltip, Legend);

const emptyDashboard = {
  totalStudents: 0,
  totalRooms: 0,
  availableRooms: 0,
  availableBeds: 0,
  revenueCollected: 0,
  revenueByMonth: [],
  occupancyByType: [],
  feesByStatus: [],
};

export default function DashboardPage() {
  const [dashboard, setDashboard] = useState(emptyDashboard);
  const [error, setError] = useState('');
  const [loading, setLoading] = useState(true);

  useEffect(() => {
    let active = true;

    async function loadDashboard() {
      try {
        const data = await fetchDashboard();
        if (active) {
          setDashboard(data);
        }
      } catch (requestError) {
        if (active) {
          setError(getRequestErrorMessage(requestError, 'Unable to load dashboard analytics.'));
        }
      } finally {
        if (active) {
          setLoading(false);
        }
      }
    }

    loadDashboard();
    return () => {
      active = false;
    };
  }, []);

  const revenueChartData = {
    labels: dashboard.revenueByMonth.map((item) => item.label),
    datasets: [
      {
        label: 'Revenue',
        data: dashboard.revenueByMonth.map((item) => item.value),
        backgroundColor: '#ff8a3d',
        borderRadius: 12,
      },
    ],
  };

  const occupancyChartData = {
    labels: dashboard.occupancyByType.map((item) => item.label),
    datasets: [
      {
        label: 'Occupied beds',
        data: dashboard.occupancyByType.map((item) => item.value),
        backgroundColor: ['#0f766e', '#1d4ed8', '#f97316'],
      },
    ],
  };

  if (loading) {
    return <div className="empty-state">Loading dashboard...</div>;
  }

  return (
    <div className="page-stack">
      {error ? <div className="notice error">{error}</div> : null}

      <section className="stats-grid">
        <StatCard label="Total students" value={dashboard.totalStudents} highlight />
        <StatCard label="Total rooms" value={dashboard.totalRooms} />
        <StatCard label="Available rooms" value={dashboard.availableRooms} />
        <StatCard label="Available beds" value={dashboard.availableBeds} />
        <StatCard label="Revenue collected" value={`₹${dashboard.revenueCollected.toLocaleString()}`} />
      </section>

      <section className="dashboard-grid">
        <article className="chart-card">
          <div className="card-head">
            <h3>Monthly revenue</h3>
            <span>Paid fees grouped by month</span>
          </div>
          {dashboard.revenueByMonth.length ? (
            <Bar data={revenueChartData} options={{ responsive: true, plugins: { legend: { display: false } } }} />
          ) : (
            <div className="empty-state">No paid fees available for charting yet.</div>
          )}
        </article>

        <article className="chart-card">
          <div className="card-head">
            <h3>Occupancy by room type</h3>
            <span>Current occupied beds across room categories</span>
          </div>
          {dashboard.occupancyByType.length ? (
            <Doughnut data={occupancyChartData} />
          ) : (
            <div className="empty-state">Add rooms and allocations to see occupancy insights.</div>
          )}
        </article>
      </section>
    </div>
  );
}
