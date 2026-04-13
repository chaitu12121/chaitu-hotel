export default function StatCard({ label, value, highlight }) {
  return (
    <article className={`stat-card ${highlight ? 'highlight' : ''}`}>
      <span>{label}</span>
      <strong>{value}</strong>
    </article>
  );
}
