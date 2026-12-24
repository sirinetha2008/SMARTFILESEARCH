import { useEffect, useState, type FormEvent } from 'react';
import { X, AlertTriangle } from 'lucide-react';
import type { ContactRecord, DocumentRecord } from '../services/types';
import { api } from '../services/api';

interface Props {
  open: boolean;
  initialType: 'contact' | 'document';
  editingContact?: ContactRecord | null;
  editingDocument?: DocumentRecord | null;
  onClose: () => void;
  onSaved: (message: string) => void;
}

export function RecordModal({
  open,
  initialType,
  editingContact,
  editingDocument,
  onClose,
  onSaved,
}: Props) {
  const isEditing = Boolean(editingContact || editingDocument);
  const [recordType, setRecordType] = useState<'contact' | 'document'>(initialType);
  const [busy, setBusy] = useState(false);
  const [error, setError] = useState<string | null>(null);

  // Contact fields
  const [fullName, setFullName] = useState('');
  const [phoneNumber, setPhoneNumber] = useState('');
  const [email, setEmail] = useState('');
  const [organization, setOrganization] = useState('');
  const [address, setAddress] = useState('');
  const [contactCategory, setContactCategory] = useState('Faculty');

  // Document fields
  const [documentName, setDocumentName] = useState('');
  const [fileType, setFileType] = useState('PDF');
  const [fileSizeKb, setFileSizeKb] = useState('250');
  const [filePath, setFilePath] = useState('');
  const [docCategory, setDocCategory] = useState('Academic');
  const [tags, setTags] = useState('');

  useEffect(() => {
    if (!open) return;
    setError(null);
    if (editingContact) {
      setRecordType('contact');
      setFullName(editingContact.fullName);
      setPhoneNumber(editingContact.phoneNumber);
      setEmail(editingContact.email);
      setOrganization(editingContact.organization);
      setAddress(editingContact.address);
      setContactCategory(editingContact.category || 'General');
    } else if (editingDocument) {
      setRecordType('document');
      setDocumentName(editingDocument.documentName);
      setFileType(editingDocument.fileType);
      setFileSizeKb(String(editingDocument.fileSizeKb));
      setFilePath(editingDocument.filePath);
      setDocCategory(editingDocument.category || 'General');
      setTags((editingDocument.tags || []).join(', '));
    } else {
      setRecordType(initialType);
      setFullName('');
      setPhoneNumber('');
      setEmail('');
      setOrganization('');
      setAddress('');
      setContactCategory('General');
      setDocumentName('');
      setFileType('PDF');
      setFileSizeKb('256');
      setFilePath('');
      setDocCategory('Academic');
      setTags('');
    }
  }, [open, initialType, editingContact, editingDocument]);

  if (!open) return null;

  const handleSubmit = async (e: FormEvent) => {
    e.preventDefault();
    setError(null);
    setBusy(true);
    try {
      if (recordType === 'contact') {
        const payload = {
          fullName,
          phoneNumber,
          email,
          organization,
          address,
          category: contactCategory,
        };
        if (editingContact) {
          const res = await api.updateContact(editingContact.id, payload);
          onSaved(res.message || 'Contact updated.');
        } else {
          const res = await api.createContact(payload);
          onSaved(res.message || 'Contact created.');
        }
      } else {
        const parsedSize = Number(fileSizeKb);
        const payload = {
          documentName,
          fileType,
          fileSizeKb: Number.isFinite(parsedSize) ? parsedSize : 0,
          filePath,
          category: docCategory,
          tags: tags
            .split(',')
            .map((t) => t.trim())
            .filter(Boolean),
        };
        if (editingDocument) {
          const res = await api.updateDocument(editingDocument.id, payload);
          onSaved(res.message || 'Document updated.');
        } else {
          const res = await api.createDocument(payload);
          onSaved(res.message || 'Document created.');
        }
      }
      onClose();
    } catch (err) {
      setError(err instanceof Error ? err.message : 'Unable to save record.');
    } finally {
      setBusy(false);
    }
  };

  const inputClass =
    'w-full px-3.5 py-2.5 text-sm rounded-lg border border-neutral-300 dark:border-white/12 bg-white dark:bg-[#141414] text-neutral-900 dark:text-[#F5F5F5] placeholder:text-neutral-400 dark:placeholder:text-neutral-500 focus:outline-none focus:ring-2 focus:ring-[#E50914]/50 focus:border-[#E50914] transition-colors';
  const labelClass = 'block text-xs font-medium text-neutral-600 dark:text-[#A3A3A3] mb-1.5';

  return (
    <div
      className="fixed inset-0 z-[85] flex items-center justify-center p-4 bg-black/75 backdrop-blur-xs overflow-y-auto"
      onClick={onClose}
    >
      <div
        className="w-full max-w-lg rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] shadow-2xl my-auto"
        onClick={(e) => e.stopPropagation()}
      >
        <div className="flex items-center justify-between px-6 py-4 border-b border-neutral-200 dark:border-white/10">
          <h2 className="text-lg font-semibold text-neutral-900 dark:text-[#F5F5F5]">
            {isEditing
              ? recordType === 'contact'
                ? `Edit Contact · ${editingContact?.id}`
                : `Edit Document · ${editingDocument?.id}`
              : 'Add New Record'}
          </h2>
          <button
            onClick={onClose}
            aria-label="Close modal"
            className="p-1 text-neutral-400 hover:text-neutral-900 dark:hover:text-white cursor-pointer"
          >
            <X className="w-5 h-5" />
          </button>
        </div>

        <form onSubmit={handleSubmit} className="p-6 space-y-4">
          {!isEditing && (
            <div className="flex items-center gap-1 p-1 rounded-lg bg-neutral-100 dark:bg-[#0D0D0D]">
              <button
                type="button"
                onClick={() => {
                  setRecordType('contact');
                  setError(null);
                }}
                className={`flex-1 py-2 text-xs font-semibold rounded-md transition-colors cursor-pointer ${
                  recordType === 'contact'
                    ? 'bg-[#E50914] text-white'
                    : 'text-neutral-600 dark:text-[#A3A3A3] hover:text-neutral-900 dark:hover:text-white'
                }`}
              >
                Contact Record
              </button>
              <button
                type="button"
                onClick={() => {
                  setRecordType('document');
                  setError(null);
                }}
                className={`flex-1 py-2 text-xs font-semibold rounded-md transition-colors cursor-pointer ${
                  recordType === 'document'
                    ? 'bg-[#E50914] text-white'
                    : 'text-neutral-600 dark:text-[#A3A3A3] hover:text-neutral-900 dark:hover:text-white'
                }`}
              >
                Document Metadata
              </button>
            </div>
          )}

          {error && (
            <div className="flex items-start gap-2.5 px-3.5 py-3 rounded-lg bg-[#E50914]/10 border border-[#E50914]/30 text-sm text-[#E50914] dark:text-[#FF6B6B]">
              <AlertTriangle className="w-4 h-4 mt-0.5 shrink-0" />
              <span>{error}</span>
            </div>
          )}

          {recordType === 'contact' ? (
            <div className="grid grid-cols-1 sm:grid-cols-2 gap-4">
              <div className="sm:col-span-2">
                <label className={labelClass}>Full Name *</label>
                <input
                  required
                  value={fullName}
                  onChange={(e) => setFullName(e.target.value)}
                  placeholder="e.g., Siddharth Menon"
                  className={inputClass}
                />
              </div>
              <div>
                <label className={labelClass}>Phone Number *</label>
                <input
                  required
                  value={phoneNumber}
                  onChange={(e) => setPhoneNumber(e.target.value)}
                  placeholder="+91 98765 43210"
                  className={inputClass}
                />
              </div>
              <div>
                <label className={labelClass}>Email Address *</label>
                <input
                  required
                  type="email"
                  value={email}
                  onChange={(e) => setEmail(e.target.value)}
                  placeholder="name@aurora.edu"
                  className={inputClass}
                />
              </div>
              <div>
                <label className={labelClass}>Organization</label>
                <input
                  value={organization}
                  onChange={(e) => setOrganization(e.target.value)}
                  placeholder="Aurora University"
                  className={inputClass}
                />
              </div>
              <div>
                <label className={labelClass}>Category</label>
                <select
                  value={contactCategory}
                  onChange={(e) => setContactCategory(e.target.value)}
                  className={inputClass}
                >
                  {['General', 'Faculty', 'Student', 'Engineering', 'Partner', 'Client', 'Research', 'Staff'].map((c) => (
                    <option key={c} value={c}>
                      {c}
                    </option>
                  ))}
                </select>
              </div>
              <div className="sm:col-span-2">
                <label className={labelClass}>Address</label>
                <input
                  value={address}
                  onChange={(e) => setAddress(e.target.value)}
                  placeholder="Hyderabad, Telangana"
                  className={inputClass}
                />
              </div>
            </div>
          ) : (
            <div className="grid grid-cols-1 sm:grid-cols-2 gap-4">
              <div className="sm:col-span-2">
                <label className={labelClass}>Document Name *</label>
                <input
                  required
                  value={documentName}
                  onChange={(e) => setDocumentName(e.target.value)}
                  placeholder="e.g., Operating Systems Notes"
                  className={inputClass}
                />
              </div>
              <div>
                <label className={labelClass}>File Type *</label>
                <select value={fileType} onChange={(e) => setFileType(e.target.value)} className={inputClass}>
                  {['PDF', 'DOCX', 'XLSX', 'PPTX', 'MD', 'JSON', 'CSV', 'PNG', 'TXT', 'CPP'].map((ft) => (
                    <option key={ft} value={ft}>
                      {ft}
                    </option>
                  ))}
                </select>
              </div>
              <div>
                <label className={labelClass}>File Size (KB)</label>
                <input
                  type="number"
                  min="0"
                  step="0.1"
                  value={fileSizeKb}
                  onChange={(e) => setFileSizeKb(e.target.value)}
                  className={`${inputClass} tabular-nums`}
                />
              </div>
              <div>
                <label className={labelClass}>Category</label>
                <select value={docCategory} onChange={(e) => setDocCategory(e.target.value)} className={inputClass}>
                  {['Academic', 'Study Notes', 'Engineering', 'Analytics', 'Design', 'Personal', 'General'].map((c) => (
                    <option key={c} value={c}>
                      {c}
                    </option>
                  ))}
                </select>
              </div>
              <div>
                <label className={labelClass}>Tags (comma-separated)</label>
                <input
                  value={tags}
                  onChange={(e) => setTags(e.target.value)}
                  placeholder="ADSA, Trees, Viva"
                  className={inputClass}
                />
              </div>
              <div className="sm:col-span-2">
                <label className={labelClass}>File Path (metadata only)</label>
                <input
                  value={filePath}
                  onChange={(e) => setFilePath(e.target.value)}
                  placeholder="/vault/university/document.pdf"
                  className={`${inputClass} font-mono text-xs`}
                />
              </div>
            </div>
          )}

          <div className="pt-2 flex items-center justify-end gap-3 border-t border-neutral-200 dark:border-white/10">
            <button
              type="button"
              onClick={onClose}
              className="px-4 py-2 text-sm font-medium rounded-lg border border-neutral-300 dark:border-white/15 text-neutral-700 dark:text-neutral-200 hover:bg-neutral-100 dark:hover:bg-white/5 transition-colors cursor-pointer"
            >
              Cancel
            </button>
            <button
              type="submit"
              disabled={busy}
              className="px-5 py-2 text-sm font-semibold rounded-lg bg-[#E50914] hover:bg-[#F40612] text-white transition-colors cursor-pointer disabled:opacity-50"
            >
              {busy ? 'Indexing…' : isEditing ? 'Save Changes' : 'Create & Index'}
            </button>
          </div>
        </form>
      </div>
    </div>
  );
}
