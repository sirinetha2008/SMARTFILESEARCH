import { useEffect, useRef, useState } from 'react';
import {
  Search,
  Plus,
  Pencil,
  Trash2,
  Download,
  Upload,
  Eye,
  LayoutGrid,
  List,
} from 'lucide-react';
import { api, downloadTextFile } from '../services/api';
import type { ContactRecord } from '../services/types';

interface Props {
  refreshKey: number;
  onAdd: () => void;
  onEdit: (contact: ContactRecord) => void;
  onDelete: (contact: ContactRecord) => void;
  onView: (id: string) => void;
  onToast: (kind: 'success' | 'error' | 'info', text: string) => void;
}

const LETTERS = 'ABCDEFGHIJKLMNOPQRSTUVWXYZ'.split('');

export function ContactsPage({ refreshKey, onAdd, onEdit, onDelete, onView, onToast }: Props) {
  const [contacts, setContacts] = useState<ContactRecord[]>([]);
  const [loading, setLoading] = useState(true);
  const [query, setQuery] = useState('');
  const [prefix, setPrefix] = useState('');
  const [sort, setSort] = useState<'asc' | 'desc' | 'recent' | 'frequent'>('asc');
  const [viewMode, setViewMode] = useState<'table' | 'grid'>('table');
  const fileRef = useRef<HTMLInputElement>(null);

  useEffect(() => {
    let active = true;
    const load = async () => {
      setLoading(true);
      try {
        const res = await api.listContacts({ q: query.trim(), prefix, sort });
        if (active) setContacts(res.data);
      } catch (err) {
        if (active) onToast('error', err instanceof Error ? err.message : 'Failed to load contacts.');
      } finally {
        if (active) setLoading(false);
      }
    };
    const timer = setTimeout(load, 120);
    return () => {
      active = false;
      clearTimeout(timer);
    };
  }, [query, prefix, sort, refreshKey]);

  const handleExport = async () => {
    try {
      const res = await api.exportCsv('contacts');
      downloadTextFile(res.data.filename, res.data.csv);
      onToast('success', 'Exported contacts CSV from C++ backend.');
    } catch (err) {
      onToast('error', err instanceof Error ? err.message : 'Export failed.');
    }
  };

  const handleImportFile = async (file: File) => {
    try {
      const text = await file.text();
      const res = await api.importContactsCsv(text);
      onToast('success', res.message || `Imported ${res.data.imported} contact(s).`);
      const refreshed = await api.listContacts({ q: query.trim(), prefix, sort });
      setContacts(refreshed.data);
    } catch (err) {
      onToast('error', err instanceof Error ? err.message : 'CSV import failed.');
    }
  };

  return (
    <div className="space-y-6 page-enter">
      {/* Header Row */}
      <div className="flex flex-wrap items-center justify-between gap-4">
        <div>
          <h1 className="font-display text-3xl font-bold tracking-tight text-neutral-900 dark:text-[#F5F5F5]">
            Contacts Directory
          </h1>
          <p className="text-sm text-neutral-500 dark:text-[#A3A3A3]">
            Indexed by Hash Table (ID, phone, email), AVL Tree (prefix), and BST (alphabetical order)
          </p>
        </div>

        <div className="flex flex-wrap items-center gap-2">
          <input
            ref={fileRef}
            type="file"
            accept=".csv,text/csv"
            className="hidden"
            onChange={(e) => {
              const f = e.target.files?.[0];
              if (f) handleImportFile(f);
              e.target.value = '';
            }}
          />
          <button
            onClick={() => fileRef.current?.click()}
            className="inline-flex items-center gap-1.5 px-3.5 py-2 text-xs font-medium rounded-lg border border-neutral-300 dark:border-white/12 text-neutral-700 dark:text-neutral-200 hover:bg-neutral-100 dark:hover:bg-white/6 transition-colors whitespace-nowrap shrink-0 cursor-pointer"
          >
            <Upload className="w-3.5 h-3.5" />
            Import CSV
          </button>
          <button
            onClick={handleExport}
            className="inline-flex items-center gap-1.5 px-3.5 py-2 text-xs font-medium rounded-lg border border-neutral-300 dark:border-white/12 text-neutral-700 dark:text-neutral-200 hover:bg-neutral-100 dark:hover:bg-white/6 transition-colors whitespace-nowrap shrink-0 cursor-pointer"
          >
            <Download className="w-3.5 h-3.5" />
            Export CSV
          </button>
          <button
            onClick={onAdd}
            className="inline-flex items-center gap-1.5 px-4 py-2 text-xs font-semibold rounded-lg bg-[#E50914] hover:bg-[#F40612] text-white transition-colors whitespace-nowrap shrink-0 cursor-pointer"
          >
            <Plus className="w-4 h-4" />
            Add Contact
          </button>
        </div>
      </div>

      {/* Toolbar */}
      <div className="flex flex-wrap items-center gap-3">
        <div className="relative flex-1 min-w-[220px]">
          <Search className="absolute left-3.5 top-1/2 -translate-y-1/2 w-4 h-4 text-neutral-400" />
          <input
            value={query}
            onChange={(e) => setQuery(e.target.value)}
            placeholder="Filter by name, ID, phone, email, or organization…"
            className="w-full pl-10 pr-4 py-2 text-sm rounded-lg border border-neutral-300 dark:border-white/12 bg-white dark:bg-[#181818] text-neutral-900 dark:text-[#F5F5F5] placeholder:text-neutral-400 focus:outline-none focus:ring-2 focus:ring-[#E50914]/40 focus:border-[#E50914]"
          />
        </div>

        <select
          value={sort}
          onChange={(e) => setSort(e.target.value as typeof sort)}
          aria-label="Sort contacts"
          className="px-3 py-2 text-sm rounded-lg border border-neutral-300 dark:border-white/12 bg-white dark:bg-[#181818] text-neutral-900 dark:text-[#F5F5F5] focus:outline-none focus:border-[#E50914]"
        >
          <option value="asc">Name A → Z (BST)</option>
          <option value="desc">Name Z → A (BST)</option>
          <option value="frequent">Most Accessed</option>
          <option value="recent">Recently Added</option>
        </select>

        <div className="flex items-center p-1 rounded-lg bg-neutral-100 dark:bg-[#0D0D0D]">
          <button
            onClick={() => setViewMode('table')}
            aria-label="Table view"
            className={`p-1.5 rounded cursor-pointer ${viewMode === 'table' ? 'bg-white dark:bg-[#262626] text-[#E50914]' : 'text-neutral-500'}`}
          >
            <List className="w-4 h-4" />
          </button>
          <button
            onClick={() => setViewMode('grid')}
            aria-label="Grid view"
            className={`p-1.5 rounded cursor-pointer ${viewMode === 'grid' ? 'bg-white dark:bg-[#262626] text-[#E50914]' : 'text-neutral-500'}`}
          >
            <LayoutGrid className="w-4 h-4" />
          </button>
        </div>
      </div>

      {/* Prefix Browse Bar (AVL Tree) */}
      <div className="flex items-center gap-1 overflow-x-auto shelf-scroll pb-1">
        <button
          onClick={() => setPrefix('')}
          className={`px-2.5 py-1 text-xs font-medium rounded-md transition-colors shrink-0 cursor-pointer ${
            prefix === ''
              ? 'bg-[#E50914] text-white'
              : 'text-neutral-600 dark:text-[#A3A3A3] hover:bg-neutral-200 dark:hover:bg-white/10'
          }`}
        >
          All
        </button>
        {LETTERS.map((ch) => (
          <button
            key={ch}
            onClick={() => setPrefix(prefix === ch ? '' : ch)}
            className={`w-7 h-7 text-xs font-mono font-medium rounded-md transition-colors shrink-0 cursor-pointer ${
              prefix === ch
                ? 'bg-[#E50914] text-white'
                : 'text-neutral-600 dark:text-[#A3A3A3] hover:bg-neutral-200 dark:hover:bg-white/10'
            }`}
          >
            {ch}
          </button>
        ))}
      </div>

      {/* Content */}
      {loading ? (
        <div className="py-12 text-center text-sm text-neutral-500 dark:text-[#A3A3A3]">
          Loading contacts from C++17 backend…
        </div>
      ) : contacts.length === 0 ? (
        <div className="py-16 px-6 text-center rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818]">
          <h3 className="text-base font-semibold text-neutral-900 dark:text-[#F5F5F5]">No matching contacts</h3>
          <p className="mt-1 text-sm text-neutral-500 dark:text-[#A3A3A3]">
            {prefix || query ? 'Try clearing the prefix or search filter.' : 'Add your first contact to populate all indexes.'}
          </p>
          <button
            onClick={prefix || query ? () => { setPrefix(''); setQuery(''); } : onAdd}
            className="mt-4 px-4 py-2 text-xs font-semibold rounded-lg bg-[#E50914] text-white cursor-pointer"
          >
            {prefix || query ? 'Clear Filters' : 'Add First Contact'}
          </button>
        </div>
      ) : viewMode === 'table' ? (
        <div className="rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] overflow-x-auto">
          <table className="w-full text-left border-collapse min-w-[780px]">
            <thead>
              <tr className="border-b border-neutral-200 dark:border-white/10 text-xs font-medium text-neutral-500 dark:text-[#A3A3A3]">
                <th className="py-3 px-4">ID</th>
                <th className="py-3 px-4">Full Name</th>
                <th className="py-3 px-4">Phone</th>
                <th className="py-3 px-4">Email</th>
                <th className="py-3 px-4">Category</th>
                <th className="py-3 px-4 text-right">Access</th>
                <th className="py-3 px-4 text-right">Actions</th>
              </tr>
            </thead>
            <tbody className="divide-y divide-neutral-200 dark:divide-white/8 text-sm">
              {contacts.map((c) => (
                <tr key={c.id} className="hover:bg-neutral-50 dark:hover:bg-white/4 transition-colors">
                  <td className="py-3 px-4 font-mono text-xs tabular-nums text-neutral-500 dark:text-[#A3A3A3]">
                    {c.id}
                  </td>
                  <td className="py-3 px-4">
                    <button
                      onClick={() => onView(c.id)}
                      className="font-medium text-neutral-900 dark:text-[#F5F5F5] hover:text-[#E50914] transition-colors cursor-pointer text-left"
                    >
                      {c.fullName}
                    </button>
                    {c.organization && (
                      <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">{c.organization}</div>
                    )}
                  </td>
                  <td className="py-3 px-4 font-mono text-xs tabular-nums text-neutral-700 dark:text-neutral-300">
                    {c.phoneNumber}
                  </td>
                  <td className="py-3 px-4 text-xs text-neutral-700 dark:text-neutral-300">{c.email}</td>
                  <td className="py-3 px-4 text-xs text-neutral-600 dark:text-[#A3A3A3]">{c.category}</td>
                  <td className="py-3 px-4 font-mono text-xs tabular-nums text-right text-neutral-600 dark:text-[#A3A3A3]">
                    {c.accessCount}×
                  </td>
                  <td className="py-3 px-4">
                    <div className="flex items-center justify-end gap-1">
                      <button onClick={() => onView(c.id)} title="View" className="p-1.5 rounded text-neutral-500 hover:text-neutral-900 dark:hover:text-white cursor-pointer">
                        <Eye className="w-4 h-4" />
                      </button>
                      <button onClick={() => onEdit(c)} title="Edit" className="p-1.5 rounded text-neutral-500 hover:text-neutral-900 dark:hover:text-white cursor-pointer">
                        <Pencil className="w-4 h-4" />
                      </button>
                      <button onClick={() => onDelete(c)} title="Delete" className="p-1.5 rounded text-neutral-500 hover:text-[#E50914] cursor-pointer">
                        <Trash2 className="w-4 h-4" />
                      </button>
                    </div>
                  </td>
                </tr>
              ))}
            </tbody>
          </table>
        </div>
      ) : (
        <div className="grid grid-cols-1 sm:grid-cols-2 xl:grid-cols-3 gap-4">
          {contacts.map((c) => (
            <div
              key={c.id}
              className="p-5 rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] hover:border-[#E50914]/60 transition-colors flex flex-col justify-between gap-4"
            >
              <div>
                <div className="flex items-center justify-between text-xs font-mono tabular-nums text-neutral-500 dark:text-[#A3A3A3]">
                  <span>{c.id} · {c.category}</span>
                  <span>{c.accessCount}×</span>
                </div>
                <button
                  onClick={() => onView(c.id)}
                  className="mt-2 text-base font-semibold text-neutral-900 dark:text-[#F5F5F5] hover:text-[#E50914] text-left cursor-pointer"
                >
                  {c.fullName}
                </button>
                <div className="mt-1 text-xs text-neutral-500 dark:text-[#A3A3A3]">
                  {c.organization || 'Individual'}
                </div>
                <div className="mt-3 space-y-1 text-xs font-mono text-neutral-700 dark:text-neutral-300">
                  <div>{c.phoneNumber}</div>
                  <div className="font-sans truncate">{c.email}</div>
                </div>
              </div>
              <div className="pt-3 border-t border-neutral-200 dark:border-white/8 flex items-center justify-end gap-2">
                <button onClick={() => onEdit(c)} className="px-3 py-1 text-xs font-medium rounded hover:bg-neutral-100 dark:hover:bg-white/8 text-neutral-700 dark:text-neutral-200 cursor-pointer">
                  Edit
                </button>
                <button onClick={() => onDelete(c)} className="px-3 py-1 text-xs font-medium rounded hover:bg-[#E50914]/10 text-[#E50914] cursor-pointer">
                  Delete
                </button>
              </div>
            </div>
          ))}
        </div>
      )}
    </div>
  );
}
