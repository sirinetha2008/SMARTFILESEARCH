/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/member5_integration/RecordManager.cpp
 * Team Member: Member 5 — Backend Integration and User Interface
 * Module:      Central Record Management Service Implementation
 * Algorithms:  Coordinates O(1) HashTable exact lookup, O(log n + k) AVL
 *              prefix search, O(n) BST alphabetical traversal, O(1) DLL
 *              history head insert, O(k log n) Max-Heap ranking, O(1) Stack
 *              undo delete, and atomic JSON file persistence.
 * ============================================================================
 */

#include "RecordManager.h"
#include <algorithm>
#include <cctype>
#include <chrono>
#include <sstream>

namespace smartindex {

// ============================================================================
// UndoStack Implementation (Custom Singly-Linked LIFO Stack)
// ============================================================================

void UndoStack::enforceLimit() {
    if (size_ <= maxSize_ || !top_) return;
    DeletedRecordSnapshot* curr = top_;
    for (size_t i = 1; i < maxSize_ && curr->next; ++i) {
        curr = curr->next;
    }
    DeletedRecordSnapshot* drop = curr->next;
    curr->next = nullptr;
    while (drop) {
        DeletedRecordSnapshot* nxt = drop->next;
        delete drop;
        --size_;
        drop = nxt;
    }
}

void UndoStack::push(const Contact& c) {
    auto* node = new DeletedRecordSnapshot();
    node->type = RecordType::Contact;
    node->contact = c;
    node->deletedAt = currentIsoTimestamp();
    node->next = top_;
    top_ = node;
    ++size_;
    enforceLimit();
}

void UndoStack::push(const DocumentRecord& d) {
    auto* node = new DeletedRecordSnapshot();
    node->type = RecordType::Document;
    node->document = d;
    node->deletedAt = currentIsoTimestamp();
    node->next = top_;
    top_ = node;
    ++size_;
    enforceLimit();
}

bool UndoStack::pop(DeletedRecordSnapshot& out) {
    if (!top_) return false;
    DeletedRecordSnapshot* node = top_;
    top_ = top_->next;
    --size_;
    out.type = node->type;
    out.contact = node->contact;
    out.document = node->document;
    out.deletedAt = node->deletedAt;
    out.next = nullptr;
    delete node;
    return true;
}

void UndoStack::clear() {
    while (top_) {
        DeletedRecordSnapshot* nxt = top_->next;
        delete top_;
        top_ = nxt;
    }
    size_ = 0;
}

JsonValue UndoStack::peekListJson() const {
    JsonValue arr = JsonValue::array();
    const DeletedRecordSnapshot* curr = top_;
    while (curr) {
        JsonValue item = JsonValue::object();
        item.set("type", recordTypeToString(curr->type));
        item.set("id", curr->type == RecordType::Contact ? curr->contact.id : curr->document.id);
        item.set("label", curr->type == RecordType::Contact ? curr->contact.fullName : curr->document.documentName);
        item.set("deletedAt", curr->deletedAt);
        arr.push(item);
        curr = curr->next;
    }
    return arr;
}

// ============================================================================
// RecordManager Constructor & Bootstrap
// ============================================================================

RecordManager::RecordManager(const std::string& dataDir, bool seedIfEmpty)
    : exactSearch_(19),
      storage_(dataDir),
      undoStack_(20) {
    bool loadedContacts = storage_.loadContacts(contacts_, nextContactSeq_);
    bool loadedDocs = storage_.loadDocuments(documents_, nextDocSeq_);
    bool loadedHist = storage_.loadHistory(history_);

    if (seedIfEmpty && !loadedContacts && !loadedDocs && contacts_.empty() && documents_.empty()) {
        seedSampleData();
    }

    rebuildAllIndexes();

    if (!loadedHist && (!contacts_.empty() || !documents_.empty())) {
        // Initialize history deterministically from seeded records
        for (const auto& c : contacts_) {
            history_.recordAdded(c.id, "contact", c.fullName, c.createdAt);
            if (c.accessCount > 0) {
                history_.setAccessCount(c.id, "contact", c.fullName, c.accessCount, c.updatedAt);
            }
        }
        for (const auto& d : documents_) {
            history_.recordAdded(d.id, "document", d.documentName, d.createdAt);
            if (d.accessCount > 0) {
                history_.setAccessCount(d.id, "document", d.documentName, d.accessCount, d.updatedAt);
            }
        }
        // Populate initial recently accessed LRU list with real records
        if (contacts_.size() >= 3) {
            history_.recordAccess(contacts_[0].id, "contact", contacts_[0].fullName, "2026-12-20T09:15:00Z");
            contacts_[0].accessCount = history_.getAccessCount(contacts_[0].id);
            history_.recordAccess(contacts_[2].id, "contact", contacts_[2].fullName, "2026-12-21T14:40:00Z");
            contacts_[2].accessCount = history_.getAccessCount(contacts_[2].id);
        }
        if (documents_.size() >= 2) {
            history_.recordAccess(documents_[0].id, "document", documents_[0].documentName, "2026-12-22T11:20:00Z");
            documents_[0].accessCount = history_.getAccessCount(documents_[0].id);
            history_.recordAccess(documents_[1].id, "document", documents_[1].documentName, "2026-12-23T08:05:00Z");
            documents_[1].accessCount = history_.getAccessCount(documents_[1].id);
        }
        saveAll();
    } else {
        // Sync persisted access counters onto loaded record structs
        for (auto& c : contacts_) {
            int hc = history_.getAccessCount(c.id);
            if (hc > c.accessCount) c.accessCount = hc;
            else if (c.accessCount > hc) history_.setAccessCount(c.id, "contact", c.fullName, c.accessCount, c.updatedAt);
        }
        for (auto& d : documents_) {
            int hc = history_.getAccessCount(d.id);
            if (hc > d.accessCount) d.accessCount = hc;
            else if (d.accessCount > hc) history_.setAccessCount(d.id, "document", d.documentName, d.accessCount, d.updatedAt);
        }
    }
}

void RecordManager::seedSampleData() {
    contacts_ = {
        {"CON-1001", "Aarav Mehta", "+91 98765 43210", "aarav.mehta@aurora.edu", "Aurora University", "Hyderabad, Telangana", "Faculty", "2026-11-10T09:00:00Z", "2026-12-20T09:15:00Z", 11},
        {"CON-1002", "Ananya Rao", "+91 98450 11223", "ananya.rao@aurora.edu", "Aurora CS Dept", "Secunderabad, Telangana", "Student", "2026-11-12T10:30:00Z", "2026-12-18T12:00:00Z", 6},
        {"CON-1003", "Vikram Nair", "+91 99123 77889", "vikram.nair@meridianlabs.in", "Meridian Systems", "Bengaluru, Karnataka", "Engineering", "2026-11-15T14:00:00Z", "2026-12-21T14:40:00Z", 9},
        {"CON-1004", "Priya Sharma", "+91 97011 44556", "priya.sharma@cloudarc.io", "CloudArc Technologies", "Pune, Maharashtra", "Partner", "2026-11-18T08:45:00Z", "2026-12-14T16:20:00Z", 4},
        {"CON-1005", "Rohan Kulkarni", "+91 98220 33445", "rohan.k@aurora.edu", "Aurora University", "Hyderabad, Telangana", "Student", "2026-11-20T11:10:00Z", "2026-12-19T10:05:00Z", 5},
        {"CON-1006", "Meera Iyer", "+91 94401 66778", "meera.iyer@kestrelmedia.co", "Kestrel Media", "Chennai, Tamil Nadu", "Client", "2026-11-24T13:25:00Z", "2026-12-16T09:30:00Z", 3},
        {"CON-1007", "Aarav Mehta", "+91 91234 55667", "aarav.m.research@outlook.com", "Independent Research Lab", "Mumbai, Maharashtra", "Research", "2026-11-28T15:50:00Z", "2026-12-17T18:10:00Z", 7},
        {"CON-1008", "Kabir Deshmukh", "+91 96654 22119", "kabir.d@vectordata.org", "Vector Data Group", "Hyderabad, Telangana", "Engineering", "2026-12-01T09:40:00Z", "2026-12-15T11:55:00Z", 2},
        {"CON-1009", "Sneha Reddy", "+91 90001 88990", "sneha.reddy@aurora.edu", "Aurora Placement Cell", "Hyderabad, Telangana", "Faculty", "2026-12-04T10:00:00Z", "2026-12-22T07:50:00Z", 8},
        {"CON-1010", "Dev Patel", "+91 98980 12345", "dev.patel@northstar.dev", "Northstar Labs", "Ahmedabad, Gujarat", "Partner", "2026-12-07T16:15:00Z", "2026-12-18T14:25:00Z", 4},
        {"CON-1011", "Ishita Verma", "+91 98111 90909", "ishita.verma@aurora.edu", "Aurora Library", "Hyderabad, Telangana", "Staff", "2026-12-10T08:20:00Z", "2026-12-20T17:00:00Z", 3},
        {"CON-1012", "Karthik Subramanian", "+91 95501 76543", "karthik.s@synthbridge.com", "SynthBridge Systems", "Kochi, Kerala", "Engineering", "2026-12-14T12:00:00Z", "2026-12-21T15:30:00Z", 5}
    };
    nextContactSeq_ = 1013;

    documents_ = {
        {"DOC-2001", "ADSA Project Synopsis", "PDF", 482.5, "/vault/university/ADSA_Project_Synopsis.pdf", "Academic", {"ADSA", "Group10", "Aurora"}, "2026-11-11T09:10:00Z", "2026-12-22T11:20:00Z", 14},
        {"DOC-2002", "AVL Rotations Reference", "PDF", 1240.0, "/vault/notes/AVL_Rotations_Guide.pdf", "Study Notes", {"AVL", "Trees", "Balancing"}, "2026-11-14T13:00:00Z", "2026-12-23T08:05:00Z", 12},
        {"DOC-2003", "Hashing Benchmark Report", "XLSX", 318.2, "/vault/reports/Hashing_Benchmark.xlsx", "Analytics", {"Hashing", "Performance", "O1"}, "2026-11-19T10:25:00Z", "2026-12-18T09:45:00Z", 8},
        {"DOC-2004", "Architecture Blueprint", "PNG", 2150.0, "/vault/design/SmartIndex_Architecture.png", "Design", {"UML", "Crow", "REST"}, "2026-11-23T15:10:00Z", "2026-12-19T16:30:00Z", 7},
        {"DOC-2005", "Semester Fee Receipt", "PDF", 195.0, "/vault/finance/Semester_Fee_Receipt.pdf", "Personal", {"Finance", "2026"}, "2026-11-27T11:45:00Z", "2026-12-10T10:00:00Z", 3},
        {"DOC-2006", "Binary Search Tree Proof", "MD", 46.8, "/vault/notes/BST_Proof.md", "Study Notes", {"BST", "Traversal", "Validation"}, "2026-12-02T14:20:00Z", "2026-12-17T11:15:00Z", 6},
        {"DOC-2007", "Team Contribution Log", "DOCX", 142.3, "/vault/university/Team_Contributions.docx", "Academic", {"Group10", "Evaluation"}, "2026-12-06T09:35:00Z", "2026-12-20T14:00:00Z", 9},
        {"DOC-2008", "API Endpoint Specification", "JSON", 84.6, "/vault/docs/OpenAPI_SmartIndex.json", "Engineering", {"REST", "JSON", "Backend"}, "2026-12-09T17:10:00Z", "2026-12-22T18:20:00Z", 10},
        {"DOC-2009", "Viva Preparation Deck", "PPTX", 3420.0, "/vault/university/SmartIndex_Viva_Deck.pptx", "Academic", {"Presentation", "Viva", "ADSA"}, "2026-12-13T12:40:00Z", "2026-12-23T06:50:00Z", 11},
        {"DOC-2010", "Annual Budget Sheet", "CSV", 62.4, "/vault/finance/Annual_Budget_2026.csv", "Personal", {"Budget", "Finance"}, "2026-12-16T08:15:00Z", "2026-12-19T09:05:00Z", 2}
    };
    nextDocSeq_ = 2011;
}

void RecordManager::rebuildAllIndexes() {
    exactSearch_.clear();
    smartSearch_.clear();
    recordOrdering_.clear();

    for (const auto& c : contacts_) {
        exactSearch_.indexContact(c);
        smartSearch_.indexContact(c);
        recordOrdering_.indexContact(c);
    }
    for (const auto& d : documents_) {
        exactSearch_.indexDocument(d);
        smartSearch_.indexDocument(d);
        recordOrdering_.indexDocument(d);
    }
}

void RecordManager::saveAll() {
    storage_.saveContacts(contacts_, nextContactSeq_);
    storage_.saveDocuments(documents_, nextDocSeq_);
    storage_.saveHistory(history_);
}

int RecordManager::findContactVectorIndex(const std::string& id) const {
    for (size_t i = 0; i < contacts_.size(); ++i) {
        if (contacts_[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

int RecordManager::findDocumentVectorIndex(const std::string& id) const {
    for (size_t i = 0; i < documents_.size(); ++i) {
        if (documents_[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

JsonValue RecordManager::buildRecordJsonById(const std::string& id) const {
    int ci = findContactVectorIndex(id);
    if (ci >= 0) return contacts_[ci].toJson();
    int di = findDocumentVectorIndex(id);
    if (di >= 0) return documents_[di].toJson();
    return JsonValue(nullptr);
}

bool RecordManager::isValidEmailFormat(const std::string& email) const {
    std::string e = trim(email);
    if (e.empty()) return false;
    size_t at = e.find('@');
    size_t dot = e.rfind('.');
    return at != std::string::npos && at > 0 && dot != std::string::npos && dot > at + 1 && dot + 1 < e.size() && e.find(' ') == std::string::npos;
}

bool RecordManager::validateContactInput(const std::string& fullName, const std::string& phone, const std::string& email, std::string& err) const {
    if (trim(fullName).size() < 2) {
        err = "Full name must be at least 2 characters.";
        return false;
    }
    std::string normPhone = normalizePhone(phone);
    if (normPhone.size() < 7 || normPhone.size() > 15) {
        err = "Phone number must contain between 7 and 15 digits.";
        return false;
    }
    if (!isValidEmailFormat(email)) {
        err = "Please provide a valid email address.";
        return false;
    }
    return true;
}

bool RecordManager::validateDocumentInput(const std::string& docName, const std::string& fileType, double sizeKb, std::string& err) const {
    if (trim(docName).size() < 2) {
        err = "Document name must be at least 2 characters.";
        return false;
    }
    if (trim(fileType).empty()) {
        err = "File type is required (e.g., PDF, DOCX, XLSX).";
        return false;
    }
    if (sizeKb < 0.0) {
        err = "File size cannot be negative.";
        return false;
    }
    return true;
}

std::string RecordManager::generateContactId() {
    std::string candidate;
    std::string existing;
    do {
        candidate = "CON-" + std::to_string(nextContactSeq_++);
    } while (exactSearch_.findById(candidate, existing));
    return candidate;
}

std::string RecordManager::generateDocumentId() {
    std::string candidate;
    std::string existing;
    do {
        candidate = "DOC-" + std::to_string(nextDocSeq_++);
    } while (exactSearch_.findById(candidate, existing));
    return candidate;
}

void RecordManager::pushUniqueId(std::vector<std::string>& dest, const std::string& id) const {
    if (std::find(dest.begin(), dest.end(), id) == dest.end()) {
        dest.push_back(id);
    }
}

size_t RecordManager::contactCount() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return contacts_.size();
}

size_t RecordManager::documentCount() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return documents_.size();
}

// ============================================================================
// Contact CRUD Operations
// ============================================================================

ApiResult RecordManager::listContacts(const std::string& query, const std::string& prefix, const std::string& sort) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<std::string> orderedIds = recordOrdering_.getAlphabeticalIds(sort == "desc");
    std::string normQ = normalizeName(query);
    std::string normP = normalizeName(prefix);
    std::string phoneQ = normalizePhone(query);

    std::vector<std::string> candidateIds;
    if (!normP.empty()) {
        candidateIds = smartSearch_.searchByPrefix(normP);
    }

    JsonValue arr = JsonValue::array();
    for (const auto& id : orderedIds) {
        int idx = findContactVectorIndex(id);
        if (idx < 0) continue;
        const Contact& c = contacts_[idx];

        if (!normP.empty() && std::find(candidateIds.begin(), candidateIds.end(), id) == candidateIds.end()) {
            continue;
        }
        if (!normQ.empty()) {
            bool match = normalizeName(c.fullName).find(normQ) != std::string::npos ||
                         normalizeEmail(c.email).find(normQ) != std::string::npos ||
                         toLowerCopy(c.id).find(normQ) != std::string::npos ||
                         normalizeName(c.organization).find(normQ) != std::string::npos ||
                         normalizeName(c.category).find(normQ) != std::string::npos ||
                         (!phoneQ.empty() && normalizePhone(c.phoneNumber).find(phoneQ) != std::string::npos);
            if (!match) continue;
        }
        arr.push(c.toJson());
    }

    // If sorting by recent/frequent
    if (sort == "frequent" && arr.arr.size() > 1) {
        std::sort(arr.arr.begin(), arr.arr.end(), [](const JsonValue& a, const JsonValue& b) {
            return a.getNumber("accessCount") > b.getNumber("accessCount");
        });
    } else if (sort == "recent" && arr.arr.size() > 1) {
        std::sort(arr.arr.begin(), arr.arr.end(), [](const JsonValue& a, const JsonValue& b) {
            return a.getString("createdAt") > b.getString("createdAt");
        });
    }

    ApiResult res;
    res.data = arr;
    return res;
}

ApiResult RecordManager::createContact(const JsonValue& body) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::string fullName = trim(body.getString("fullName", body.getString("name")));
    std::string phone = trim(body.getString("phoneNumber"));
    std::string email = trim(body.getString("email"));
    std::string org = trim(body.getString("organization"));
    std::string address = trim(body.getString("address"));
    std::string category = trim(body.getString("category", "General"));
    if (category.empty()) category = "General";

    std::string err;
    if (!validateContactInput(fullName, phone, email, err)) {
        return {400, false, err, JsonValue::object()};
    }

    DuplicateCheckResult dup = exactSearch_.checkDuplicate(phone, email);
    if (dup.isDuplicate) {
        ++duplicateBlocks_;
        JsonValue info = JsonValue::object();
        info.set("duplicateField", dup.field);
        info.set("existingId", dup.existingId);
        return {409, false, dup.message, info};
    }

    Contact c;
    c.id = generateContactId();
    c.fullName = fullName;
    c.phoneNumber = phone;
    c.email = email;
    c.organization = org;
    c.address = address;
    c.category = category;
    c.createdAt = currentIsoTimestamp();
    c.updatedAt = c.createdAt;
    c.accessCount = 0;

    contacts_.push_back(c);
    exactSearch_.indexContact(c);
    smartSearch_.indexContact(c);
    recordOrdering_.indexContact(c);
    history_.recordAdded(c.id, "contact", c.fullName, c.createdAt);
    ++totalOperations_;
    saveAll();

    return {201, true, "Contact created and indexed across Hash Table, AVL Tree, BST, and Linked List.", c.toJson()};
}

ApiResult RecordManager::updateContact(const std::string& id, const JsonValue& body) {
    std::lock_guard<std::mutex> lock(mutex_);
    int idx = findContactVectorIndex(id);
    if (idx < 0) {
        return {404, false, "Contact " + id + " not found.", JsonValue::object()};
    }

    Contact oldC = contacts_[idx];
    std::string fullName = body.has("fullName") ? trim(body.getString("fullName")) : (body.has("name") ? trim(body.getString("name")) : oldC.fullName);
    std::string phone = body.has("phoneNumber") ? trim(body.getString("phoneNumber")) : oldC.phoneNumber;
    std::string email = body.has("email") ? trim(body.getString("email")) : oldC.email;
    std::string org = body.has("organization") ? trim(body.getString("organization")) : oldC.organization;
    std::string address = body.has("address") ? trim(body.getString("address")) : oldC.address;
    std::string category = body.has("category") ? trim(body.getString("category")) : oldC.category;
    if (category.empty()) category = "General";

    std::string err;
    if (!validateContactInput(fullName, phone, email, err)) {
        return {400, false, err, JsonValue::object()};
    }

    DuplicateCheckResult dup = exactSearch_.checkDuplicate(phone, email, id);
    if (dup.isDuplicate) {
        ++duplicateBlocks_;
        JsonValue info = JsonValue::object();
        info.set("duplicateField", dup.field);
        info.set("existingId", dup.existingId);
        return {409, false, dup.message, info};
    }

    Contact newC = oldC;
    newC.fullName = fullName;
    newC.phoneNumber = phone;
    newC.email = email;
    newC.organization = org;
    newC.address = address;
    newC.category = category;
    newC.updatedAt = currentIsoTimestamp();

    contacts_[idx] = newC;
    exactSearch_.updateContact(oldC, newC);
    smartSearch_.updateContact(oldC, newC);
    recordOrdering_.updateContact(oldC, newC);
    history_.updateRecordLabel(id, newC.fullName);
    ++totalOperations_;
    saveAll();

    return {200, true, "Contact updated consistently across all indexes.", newC.toJson()};
}

ApiResult RecordManager::deleteContact(const std::string& id) {
    std::lock_guard<std::mutex> lock(mutex_);
    int idx = findContactVectorIndex(id);
    if (idx < 0) {
        return {404, false, "Contact " + id + " not found.", JsonValue::object()};
    }

    Contact target = contacts_[idx];
    undoStack_.push(target);

    exactSearch_.removeContact(target);
    smartSearch_.removeContact(target);
    recordOrdering_.removeContact(target);
    history_.removeRecord(id);
    contacts_.erase(contacts_.begin() + idx);
    ++totalOperations_;
    saveAll();

    JsonValue info = JsonValue::object();
    info.set("deletedId", id);
    info.set("undoStackSize", undoStack_.size());
    return {200, true, "Contact deleted and pushed to Undo Stack.", info};
}

// ============================================================================
// Document Metadata CRUD Operations
// ============================================================================

ApiResult RecordManager::listDocuments(const std::string& query, const std::string& prefix, const std::string& sort) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<std::string> orderedIds = recordOrdering_.getAlphabeticalIds(sort == "desc");
    std::string normQ = normalizeName(query);
    std::string normP = normalizeName(prefix);

    std::vector<std::string> candidateIds;
    if (!normP.empty()) {
        candidateIds = smartSearch_.searchByPrefix(normP);
    }

    JsonValue arr = JsonValue::array();
    for (const auto& id : orderedIds) {
        int idx = findDocumentVectorIndex(id);
        if (idx < 0) continue;
        const DocumentRecord& d = documents_[idx];

        if (!normP.empty() && std::find(candidateIds.begin(), candidateIds.end(), id) == candidateIds.end()) {
            continue;
        }
        if (!normQ.empty()) {
            bool tagHit = false;
            for (const auto& t : d.tags) {
                if (normalizeName(t).find(normQ) != std::string::npos) {
                    tagHit = true;
                    break;
                }
            }
            bool match = normalizeName(d.documentName).find(normQ) != std::string::npos ||
                         toLowerCopy(d.id).find(normQ) != std::string::npos ||
                         toLowerCopy(d.fileType).find(normQ) != std::string::npos ||
                         normalizeName(d.category).find(normQ) != std::string::npos ||
                         normalizeName(d.filePath).find(normQ) != std::string::npos ||
                         tagHit;
            if (!match) continue;
        }
        arr.push(d.toJson());
    }

    if (sort == "frequent" && arr.arr.size() > 1) {
        std::sort(arr.arr.begin(), arr.arr.end(), [](const JsonValue& a, const JsonValue& b) {
            return a.getNumber("accessCount") > b.getNumber("accessCount");
        });
    } else if (sort == "size" && arr.arr.size() > 1) {
        std::sort(arr.arr.begin(), arr.arr.end(), [](const JsonValue& a, const JsonValue& b) {
            return a.getNumber("fileSizeKb") > b.getNumber("fileSizeKb");
        });
    } else if (sort == "recent" && arr.arr.size() > 1) {
        std::sort(arr.arr.begin(), arr.arr.end(), [](const JsonValue& a, const JsonValue& b) {
            return a.getString("createdAt") > b.getString("createdAt");
        });
    }

    ApiResult res;
    res.data = arr;
    return res;
}

ApiResult RecordManager::createDocument(const JsonValue& body) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::string docName = trim(body.getString("documentName", body.getString("name")));
    std::string fileType = trim(body.getString("fileType", "PDF"));
    std::transform(fileType.begin(), fileType.end(), fileType.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    double sizeKb = body.getNumber("fileSizeKb", body.getNumber("fileSize", 0.0));
    std::string filePath = trim(body.getString("filePath"));
    std::string category = trim(body.getString("category", "General"));
    if (category.empty()) category = "General";

    std::string err;
    if (!validateDocumentInput(docName, fileType, sizeKb, err)) {
        return {400, false, err, JsonValue::object()};
    }

    DocumentRecord d;
    d.id = generateDocumentId();
    d.documentName = docName;
    d.fileType = fileType;
    d.fileSizeKb = sizeKb;
    d.filePath = filePath.empty() ? ("/vault/" + toLowerCopy(category) + "/" + docName + "." + toLowerCopy(fileType)) : filePath;
    d.category = category;
    if (body.has("tags") && body.get("tags").isArray()) {
        for (const auto& t : body.get("tags").arr) {
            if (t.isString() && !trim(t.str).empty()) d.tags.push_back(trim(t.str));
        }
    } else if (body.has("tags") && body.get("tags").isString()) {
        std::istringstream iss(body.getString("tags"));
        std::string item;
        while (std::getline(iss, item, ',')) {
            if (!trim(item).empty()) d.tags.push_back(trim(item));
        }
    }
    d.createdAt = currentIsoTimestamp();
    d.updatedAt = d.createdAt;
    d.accessCount = 0;

    documents_.push_back(d);
    exactSearch_.indexDocument(d);
    smartSearch_.indexDocument(d);
    recordOrdering_.indexDocument(d);
    history_.recordAdded(d.id, "document", d.documentName, d.createdAt);
    ++totalOperations_;
    saveAll();

    return {201, true, "Document metadata indexed across Hash Table, AVL Tree, BST, and Linked List.", d.toJson()};
}

ApiResult RecordManager::updateDocument(const std::string& id, const JsonValue& body) {
    std::lock_guard<std::mutex> lock(mutex_);
    int idx = findDocumentVectorIndex(id);
    if (idx < 0) {
        return {404, false, "Document " + id + " not found.", JsonValue::object()};
    }

    DocumentRecord oldD = documents_[idx];
    std::string docName = body.has("documentName") ? trim(body.getString("documentName")) : (body.has("name") ? trim(body.getString("name")) : oldD.documentName);
    std::string fileType = body.has("fileType") ? trim(body.getString("fileType")) : oldD.fileType;
    std::transform(fileType.begin(), fileType.end(), fileType.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    double sizeKb = body.has("fileSizeKb") ? body.getNumber("fileSizeKb") : (body.has("fileSize") ? body.getNumber("fileSize") : oldD.fileSizeKb);
    std::string filePath = body.has("filePath") ? trim(body.getString("filePath")) : oldD.filePath;
    std::string category = body.has("category") ? trim(body.getString("category")) : oldD.category;
    if (category.empty()) category = "General";

    std::string err;
    if (!validateDocumentInput(docName, fileType, sizeKb, err)) {
        return {400, false, err, JsonValue::object()};
    }

    DocumentRecord newD = oldD;
    newD.documentName = docName;
    newD.fileType = fileType;
    newD.fileSizeKb = sizeKb;
    newD.filePath = filePath;
    newD.category = category;
    if (body.has("tags")) {
        newD.tags.clear();
        if (body.get("tags").isArray()) {
            for (const auto& t : body.get("tags").arr) {
                if (t.isString() && !trim(t.str).empty()) newD.tags.push_back(trim(t.str));
            }
        } else if (body.get("tags").isString()) {
            std::istringstream iss(body.getString("tags"));
            std::string item;
            while (std::getline(iss, item, ',')) {
                if (!trim(item).empty()) newD.tags.push_back(trim(item));
            }
        }
    }
    newD.updatedAt = currentIsoTimestamp();

    documents_[idx] = newD;
    smartSearch_.updateDocument(oldD, newD);
    recordOrdering_.updateDocument(oldD, newD);
    history_.updateRecordLabel(id, newD.documentName);
    ++totalOperations_;
    saveAll();

    return {200, true, "Document metadata updated across all indexes.", newD.toJson()};
}

ApiResult RecordManager::deleteDocument(const std::string& id) {
    std::lock_guard<std::mutex> lock(mutex_);
    int idx = findDocumentVectorIndex(id);
    if (idx < 0) {
        return {404, false, "Document " + id + " not found.", JsonValue::object()};
    }

    DocumentRecord target = documents_[idx];
    undoStack_.push(target);

    exactSearch_.removeDocument(target);
    smartSearch_.removeDocument(target);
    recordOrdering_.removeDocument(target);
    history_.removeRecord(id);
    documents_.erase(documents_.begin() + idx);
    ++totalOperations_;
    saveAll();

    JsonValue info = JsonValue::object();
    info.set("deletedId", id);
    info.set("undoStackSize", undoStack_.size());
    return {200, true, "Document deleted and pushed to Undo Stack.", info};
}

// ============================================================================
// Unified Smart Search, Prefix Search & Record Retrieval
// ============================================================================

ApiResult RecordManager::smartSearch(const std::string& query, const std::string& typeFilter) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::string q = trim(query);
    if (q.empty()) {
        JsonValue payload = JsonValue::object();
        payload.set("query", "");
        payload.set("dataStructure", "None");
        payload.set("complexity", "—");
        payload.set("executionTimeUs", 0.0);
        payload.set("results", JsonValue::array());
        payload.set("count", 0);
        return {200, true, "Enter a name, ID, phone number, email, or prefix to search.", payload};
    }

    auto start = std::chrono::high_resolution_clock::now();
    std::vector<std::string> matchedIds;
    std::string dsUsed;
    std::string complexity;
    std::string foundId;

    // 1. Exact ID lookup via Hash Table — O(1) average
    std::string upperQ = q;
    std::transform(upperQ.begin(), upperQ.end(), upperQ.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    if (exactSearch_.findById(upperQ, foundId) || exactSearch_.findById(q, foundId)) {
        pushUniqueId(matchedIds, foundId);
        dsUsed = "Hash Table (ID Index)";
        complexity = "O(1) average, O(n) worst-case";
    }
    // 2. Exact Email lookup via Hash Table — O(1) average
    else if (q.find('@') != std::string::npos && exactSearch_.findByEmail(q, foundId)) {
        pushUniqueId(matchedIds, foundId);
        dsUsed = "Hash Table (Email Index)";
        complexity = "O(1) average, O(n) worst-case";
    }
    // 3. Phone lookup via Hash Table — O(1) average
    else if (normalizePhone(q).size() >= 7 && exactSearch_.findByPhone(q, foundId)) {
        pushUniqueId(matchedIds, foundId);
        dsUsed = "Hash Table (Phone Index)";
        complexity = "O(1) average, O(n) worst-case";
    } else {
        // 4. Exact name lookup via AVL Tree — O(log n + k)
        std::vector<std::string> exactNameIds = smartSearch_.searchExactName(q);
        if (!exactNameIds.empty()) {
            matchedIds = exactNameIds;
            dsUsed = "AVL Tree (Exact Name Search)";
            complexity = "O(log n + k)";
        } else {
            // 5. Prefix range search via AVL Tree — O(log n + k)
            std::vector<std::string> prefixIds = smartSearch_.searchByPrefix(q);
            if (!prefixIds.empty()) {
                matchedIds = prefixIds;
                dsUsed = "AVL Tree (Prefix Range Search)";
                complexity = "O(log n + k)";
            } else {
                // 6. Fallback substring scan across metadata (tags/org/partial phone/email)
                std::string normQ = normalizeName(q);
                std::string phoneQ = normalizePhone(q);
                for (const auto& c : contacts_) {
                    if (normalizeName(c.fullName).find(normQ) != std::string::npos ||
                        normalizeEmail(c.email).find(normQ) != std::string::npos ||
                        normalizeName(c.organization).find(normQ) != std::string::npos ||
                        (!phoneQ.empty() && normalizePhone(c.phoneNumber).find(phoneQ) != std::string::npos)) {
                        pushUniqueId(matchedIds, c.id);
                    }
                }
                for (const auto& d : documents_) {
                    bool tagMatch = false;
                    for (const auto& t : d.tags) {
                        if (normalizeName(t).find(normQ) != std::string::npos) {
                            tagMatch = true;
                            break;
                        }
                    }
                    if (normalizeName(d.documentName).find(normQ) != std::string::npos ||
                        normalizeName(d.fileType).find(normQ) != std::string::npos ||
                        normalizeName(d.category).find(normQ) != std::string::npos ||
                        tagMatch) {
                        pushUniqueId(matchedIds, d.id);
                    }
                }
                dsUsed = matchedIds.empty() ? "Hash Table + AVL Tree (No Match)" : "Metadata Substring Scan (Fallback)";
                complexity = matchedIds.empty() ? "O(log n)" : "O(n)";
            }
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    double micros = std::chrono::duration<double, std::micro>(end - start).count();

    JsonValue results = JsonValue::array();
    for (const auto& id : matchedIds) {
        JsonValue rec = buildRecordJsonById(id);
        if (rec.isNull()) continue;
        if (typeFilter == "contact" && rec.getString("type") != "contact") continue;
        if (typeFilter == "document" && rec.getString("type") != "document") continue;
        results.push(rec);
    }

    ++totalSearches_;
    ++totalOperations_;
    lastSearchMicros_ = micros;
    lastSearchStructure_ = dsUsed;

    JsonValue payload = JsonValue::object();
    payload.set("query", q);
    payload.set("dataStructure", dsUsed);
    payload.set("complexity", complexity);
    payload.set("executionTimeUs", micros);
    payload.set("count", results.arr.size());
    payload.set("results", results);

    std::string msg = results.arr.empty()
        ? "No matching records found for \"" + q + "\"."
        : "Found " + std::to_string(results.arr.size()) + " match(es) using " + dsUsed + ".";
    return {200, true, msg, payload};
}

ApiResult RecordManager::prefixSearch(const std::string& prefix, const std::string& typeFilter) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::string p = trim(prefix);
    auto start = std::chrono::high_resolution_clock::now();
    std::vector<std::string> ids = p.empty() ? recordOrdering_.getAlphabeticalIds(false) : smartSearch_.searchByPrefix(p);
    auto end = std::chrono::high_resolution_clock::now();
    double micros = std::chrono::duration<double, std::micro>(end - start).count();

    JsonValue results = JsonValue::array();
    for (const auto& id : ids) {
        JsonValue rec = buildRecordJsonById(id);
        if (rec.isNull()) continue;
        if (typeFilter == "contact" && rec.getString("type") != "contact") continue;
        if (typeFilter == "document" && rec.getString("type") != "document") continue;
        results.push(rec);
    }

    ++totalSearches_;
    lastSearchMicros_ = micros;
    lastSearchStructure_ = "AVL Tree (Prefix Range Search)";

    JsonValue payload = JsonValue::object();
    payload.set("prefix", p);
    payload.set("dataStructure", p.empty() ? "BST (Inorder Alphabetical)" : "AVL Tree (Prefix Range Search)");
    payload.set("complexity", p.empty() ? "O(n)" : "O(log n + k)");
    payload.set("executionTimeUs", micros);
    payload.set("count", results.arr.size());
    payload.set("results", results);
    return {200, true, "Prefix browse completed.", payload};
}

ApiResult RecordManager::getRecordById(const std::string& id, bool recordAccessFlag) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::string foundId;
    if (!exactSearch_.findById(id, foundId)) {
        return {404, false, "Record " + id + " not found in Hash Table.", JsonValue::object()};
    }

    int ci = findContactVectorIndex(foundId);
    if (ci >= 0) {
        if (recordAccessFlag) {
            contacts_[ci].accessCount += 1;
            contacts_[ci].updatedAt = currentIsoTimestamp();
            history_.recordAccess(contacts_[ci].id, "contact", contacts_[ci].fullName);
            saveAll();
        }
        return {200, true, "Contact retrieved via Hash Table O(1) lookup.", contacts_[ci].toJson()};
    }

    int di = findDocumentVectorIndex(foundId);
    if (di >= 0) {
        if (recordAccessFlag) {
            documents_[di].accessCount += 1;
            documents_[di].updatedAt = currentIsoTimestamp();
            history_.recordAccess(documents_[di].id, "document", documents_[di].documentName);
            saveAll();
        }
        return {200, true, "Document retrieved via Hash Table O(1) lookup.", documents_[di].toJson()};
    }

    return {404, false, "Record index reference missing.", JsonValue::object()};
}

ApiResult RecordManager::getAlphabeticalRecords(const std::string& order) {
    std::lock_guard<std::mutex> lock(mutex_);
    bool desc = (order == "desc");
    auto start = std::chrono::high_resolution_clock::now();
    std::vector<std::string> ids = recordOrdering_.getAlphabeticalIds(desc);
    auto end = std::chrono::high_resolution_clock::now();
    double micros = std::chrono::duration<double, std::micro>(end - start).count();

    JsonValue arr = JsonValue::array();
    for (const auto& id : ids) {
        JsonValue rec = buildRecordJsonById(id);
        if (!rec.isNull()) arr.push(rec);
    }

    JsonValue payload = JsonValue::object();
    payload.set("order", desc ? "desc" : "asc");
    payload.set("dataStructure", "BST (Inorder Traversal)");
    payload.set("complexity", "O(n)");
    payload.set("executionTimeUs", micros);
    payload.set("isValidBST", recordOrdering_.isValid());
    payload.set("records", arr);
    return {200, true, "Records ordered via BST inorder traversal.", payload};
}

// ============================================================================
// History & Dashboard Stats
// ============================================================================

ApiResult RecordManager::getRecentHistory(size_t limit) {
    std::lock_guard<std::mutex> lock(mutex_);
    JsonValue payload = JsonValue::object();

    JsonValue accessedArr = JsonValue::array();
    for (const auto& e : history_.getRecentlyAccessed(limit)) {
        JsonValue item = e.toJson();
        item.set("record", buildRecordJsonById(e.recordId));
        accessedArr.push(item);
    }

    JsonValue addedArr = JsonValue::array();
    for (const auto& e : history_.getRecentlyAdded(limit)) {
        JsonValue item = e.toJson();
        item.set("record", buildRecordJsonById(e.recordId));
        addedArr.push(item);
    }

    payload.set("recentlyAccessed", accessedArr);
    payload.set("recentlyAdded", addedArr);
    payload.set("undoStack", undoStack_.peekListJson());
    return {200, true, "Recent history retrieved from Doubly Linked Lists.", payload};
}

ApiResult RecordManager::getFrequentHistory(size_t limit) {
    std::lock_guard<std::mutex> lock(mutex_);
    JsonValue arr = JsonValue::array();
    for (const auto& f : history_.getFrequentlyAccessed(limit)) {
        JsonValue item = f.toJson();
        item.set("record", buildRecordJsonById(f.recordId));
        arr.push(item);
    }
    JsonValue payload = JsonValue::object();
    payload.set("algorithm", "Binary Max-Heap Top-K Ranking");
    payload.set("complexity", "O(k log n)");
    payload.set("records", arr);
    return {200, true, "Frequently accessed ranking computed using Max-Heap.", payload};
}

ApiResult RecordManager::clearHistory() {
    std::lock_guard<std::mutex> lock(mutex_);
    history_.clearRecentAccess();
    saveAll();
    return {200, true, "Recently accessed history cleared.", JsonValue::object()};
}

ApiResult RecordManager::getDashboardStats() {
    std::lock_guard<std::mutex> lock(mutex_);
    JsonValue stats = JsonValue::object();
    stats.set("totalContacts", contacts_.size());
    stats.set("totalDocuments", documents_.size());
    stats.set("totalRecords", contacts_.size() + documents_.size());
    stats.set("totalSearches", totalSearches_);
    stats.set("totalOperations", totalOperations_);
    stats.set("duplicateBlocks", duplicateBlocks_);
    stats.set("lastSearchMicros", lastSearchMicros_);
    stats.set("lastSearchStructure", lastSearchStructure_);
    stats.set("avlHeight", smartSearch_.treeHeight());
    stats.set("avlBalanced", smartSearch_.isBalanced());
    stats.set("avlRotations", smartSearch_.totalRotations());
    stats.set("bstHeight", recordOrdering_.treeHeight());
    stats.set("bstValid", recordOrdering_.isValid());
    stats.set("undoStackSize", undoStack_.size());
    stats.set("hashing", exactSearch_.getSummaryStatsJson());

    // Recently added top 5
    JsonValue recentAdded = JsonValue::array();
    for (const auto& e : history_.getRecentlyAdded(5)) {
        JsonValue item = e.toJson();
        item.set("record", buildRecordJsonById(e.recordId));
        recentAdded.push(item);
    }
    stats.set("recentlyAdded", recentAdded);

    // Frequently accessed top 5 via Max-Heap
    JsonValue frequent = JsonValue::array();
    for (const auto& f : history_.getFrequentlyAccessed(5)) {
        JsonValue item = f.toJson();
        item.set("record", buildRecordJsonById(f.recordId));
        frequent.push(item);
    }
    stats.set("frequentlyAccessed", frequent);

    // Check duplicate-name groups from AVL (helpful academic insight)
    JsonValue duplicateNames = JsonValue::array();
    for (size_t i = 0; i < contacts_.size(); ++i) {
        for (size_t j = i + 1; j < contacts_.size(); ++j) {
            if (normalizeName(contacts_[i].fullName) == normalizeName(contacts_[j].fullName)) {
                JsonValue d = JsonValue::object();
                d.set("name", contacts_[i].fullName);
                d.set("ids", JsonValue(contacts_[i].id + ", " + contacts_[j].id));
                d.set("reason", "Same name allowed in AVL node list (unique IDs & phones)");
                duplicateNames.push(d);
            }
        }
    }
    stats.set("duplicateNameAlerts", duplicateNames);

    // Real duplicate phone/email detection check (should be 0 when enforced)
    JsonValue dupWarnings = JsonValue::array();
    for (size_t i = 0; i < contacts_.size(); ++i) {
        for (size_t j = i + 1; j < contacts_.size(); ++j) {
            if (normalizePhone(contacts_[i].phoneNumber) == normalizePhone(contacts_[j].phoneNumber)) {
                JsonValue w = JsonValue::object();
                w.set("field", "phone");
                w.set("value", contacts_[i].phoneNumber);
                w.set("ids", contacts_[i].id + ", " + contacts_[j].id);
                dupWarnings.push(w);
            }
            if (normalizeEmail(contacts_[i].email) == normalizeEmail(contacts_[j].email)) {
                JsonValue w = JsonValue::object();
                w.set("field", "email");
                w.set("value", contacts_[i].email);
                w.set("ids", contacts_[i].id + ", " + contacts_[j].id);
                dupWarnings.push(w);
            }
        }
    }
    stats.set("duplicateAlerts", dupWarnings);
    stats.set("duplicateAlertCount", dupWarnings.arr.size());

    return {200, true, "Dashboard statistics computed from live C++ indexes.", stats};
}

// ============================================================================
// DSA Visualization Endpoints (Live Backend Structures)
// ============================================================================

ApiResult RecordManager::getHashingVisualization() {
    std::lock_guard<std::mutex> lock(mutex_);
    return {200, true, "Live hash table buckets and collisions.", exactSearch_.toVisualizationJson()};
}

ApiResult RecordManager::getAvlVisualization() {
    std::lock_guard<std::mutex> lock(mutex_);
    return {200, true, "Live AVL tree structure, heights, balance factors, and rotations.", smartSearch_.toVisualizationJson()};
}

ApiResult RecordManager::getBstVisualization() {
    std::lock_guard<std::mutex> lock(mutex_);
    return {200, true, "Live BST structure and traversals.", recordOrdering_.toVisualizationJson()};
}

ApiResult RecordManager::getLinkedListVisualization() {
    std::lock_guard<std::mutex> lock(mutex_);
    JsonValue viz = history_.toVisualizationJson();
    viz.set("undoStack", undoStack_.peekListJson());
    return {200, true, "Live Doubly Linked List and Max-Heap ranking.", viz};
}

// ============================================================================
// Optional Advanced Features: Undo Stack, Benchmark, CSV Import/Export
// ============================================================================

ApiResult RecordManager::undoLastDelete() {
    std::lock_guard<std::mutex> lock(mutex_);
    DeletedRecordSnapshot snap;
    if (!undoStack_.pop(snap)) {
        return {404, false, "Undo stack is empty — no deleted records to restore.", JsonValue::object()};
    }

    if (snap.type == RecordType::Contact) {
        DuplicateCheckResult dup = exactSearch_.checkDuplicate(snap.contact.phoneNumber, snap.contact.email);
        if (dup.isDuplicate) {
            return {409, false, "Cannot restore contact: " + dup.message, JsonValue::object()};
        }
        contacts_.push_back(snap.contact);
        exactSearch_.indexContact(snap.contact);
        smartSearch_.indexContact(snap.contact);
        recordOrdering_.indexContact(snap.contact);
        history_.recordAdded(snap.contact.id, "contact", snap.contact.fullName);
        saveAll();
        return {200, true, "Restored contact " + snap.contact.fullName + " (" + snap.contact.id + ") from Undo Stack.", snap.contact.toJson()};
    } else {
        documents_.push_back(snap.document);
        exactSearch_.indexDocument(snap.document);
        smartSearch_.indexDocument(snap.document);
        recordOrdering_.indexDocument(snap.document);
        history_.recordAdded(snap.document.id, "document", snap.document.documentName);
        saveAll();
        return {200, true, "Restored document " + snap.document.documentName + " (" + snap.document.id + ") from Undo Stack.", snap.document.toJson()};
    }
}

ApiResult RecordManager::benchmarkSearch(const std::string& query) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::string q = trim(query);
    if (q.empty() && !contacts_.empty()) q = contacts_.back().fullName;
    if (q.empty()) {
        return {400, false, "No records available to benchmark.", JsonValue::object()};
    }

    const int iterations = 200;
    std::string normQ = normalizeName(q);
    std::string foundId;
    size_t indexedMatches = 0;
    size_t linearMatches = 0;

    // Indexed search (Hash Table / AVL Tree)
    auto t1 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        if (exactSearch_.findById(q, foundId)) {
            indexedMatches = 1;
        } else {
            auto r = smartSearch_.searchByPrefix(q);
            indexedMatches = r.size();
        }
    }
    auto t2 = std::chrono::high_resolution_clock::now();
    double indexedUs = std::chrono::duration<double, std::micro>(t2 - t1).count() / iterations;

    // Linear scan baseline
    auto t3 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        size_t hits = 0;
        for (const auto& c : contacts_) {
            if (c.id == q || normalizeName(c.fullName).compare(0, normQ.size(), normQ) == 0) ++hits;
        }
        for (const auto& d : documents_) {
            if (d.id == q || normalizeName(d.documentName).compare(0, normQ.size(), normQ) == 0) ++hits;
        }
        linearMatches = hits;
    }
    auto t4 = std::chrono::high_resolution_clock::now();
    double linearUs = std::chrono::duration<double, std::micro>(t4 - t3).count() / iterations;

    JsonValue out = JsonValue::object();
    out.set("query", q);
    out.set("iterations", iterations);
    out.set("totalRecords", contacts_.size() + documents_.size());
    out.set("indexedAvgUs", indexedUs);
    out.set("linearAvgUs", linearUs);
    out.set("indexedMatches", indexedMatches);
    out.set("linearMatches", linearMatches);
    out.set("speedupFactor", indexedUs > 0.001 ? (linearUs / indexedUs) : 1.0);
    return {200, true, "Measured real C++ linear vs indexed search performance.", out};
}

std::string RecordManager::csvEscape(const std::string& val) const {
    if (val.find_first_of(",\"\n\r") == std::string::npos) return val;
    std::string out = "\"";
    for (char c : val) {
        if (c == '\"') out += "\"\"";
        else out += c;
    }
    out += "\"";
    return out;
}

std::vector<std::string> RecordManager::parseCsvLine(const std::string& line) const {
    std::vector<std::string> cols;
    std::string field;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (inQuotes) {
            if (c == '\"') {
                if (i + 1 < line.size() && line[i + 1] == '\"') {
                    field.push_back('\"');
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                field.push_back(c);
            }
        } else {
            if (c == '\"') inQuotes = true;
            else if (c == ',') {
                cols.push_back(trim(field));
                field.clear();
            } else {
                field.push_back(c);
            }
        }
    }
    cols.push_back(trim(field));
    return cols;
}

ApiResult RecordManager::exportCsv(const std::string& target) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::ostringstream oss;
    if (target == "documents") {
        oss << "ID,DocumentName,FileType,FileSizeKB,FilePath,Category,Tags,CreatedAt,AccessCount\n";
        for (const auto& d : documents_) {
            std::string tagsJoined;
            for (size_t i = 0; i < d.tags.size(); ++i) {
                if (i > 0) tagsJoined += ";";
                tagsJoined += d.tags[i];
            }
            oss << csvEscape(d.id) << "," << csvEscape(d.documentName) << ","
                << csvEscape(d.fileType) << "," << d.fileSizeKb << ","
                << csvEscape(d.filePath) << "," << csvEscape(d.category) << ","
                << csvEscape(tagsJoined) << "," << csvEscape(d.createdAt) << ","
                << d.accessCount << "\n";
        }
    } else {
        oss << "ID,FullName,PhoneNumber,Email,Organization,Address,Category,CreatedAt,AccessCount\n";
        for (const auto& c : contacts_) {
            oss << csvEscape(c.id) << "," << csvEscape(c.fullName) << ","
                << csvEscape(c.phoneNumber) << "," << csvEscape(c.email) << ","
                << csvEscape(c.organization) << "," << csvEscape(c.address) << ","
                << csvEscape(c.category) << "," << csvEscape(c.createdAt) << ","
                << c.accessCount << "\n";
        }
    }
    JsonValue out = JsonValue::object();
    out.set("filename", target == "documents" ? "smartindex_documents.csv" : "smartindex_contacts.csv");
    out.set("csv", oss.str());
    return {200, true, "CSV export generated.", out};
}

ApiResult RecordManager::importContactsCsv(const std::string& csvText) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::istringstream iss(csvText);
    std::string line;
    int imported = 0;
    int skipped = 0;
    bool firstLine = true;

    while (std::getline(iss, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (trim(line).empty()) continue;
        auto cols = parseCsvLine(line);
        if (firstLine) {
            firstLine = false;
            std::string firstLower = toLowerCopy(cols[0]);
            if (firstLower == "id" || firstLower == "fullname" || firstLower == "name") continue;
        }
        // Accept either (FullName,Phone,Email,Org,Address,Category) or export format with ID at col 0
        size_t offset = (cols.size() >= 7 && cols[0].rfind("CON-", 0) == 0) ? 1 : 0;
        if (cols.size() < offset + 3) {
            ++skipped;
            continue;
        }
        std::string fullName = cols[offset];
        std::string phone = cols[offset + 1];
        std::string email = cols[offset + 2];
        std::string org = cols.size() > offset + 3 ? cols[offset + 3] : "";
        std::string address = cols.size() > offset + 4 ? cols[offset + 4] : "";
        std::string category = cols.size() > offset + 5 && !cols[offset + 5].empty() ? cols[offset + 5] : "General";

        std::string err;
        if (!validateContactInput(fullName, phone, email, err) || exactSearch_.checkDuplicate(phone, email).isDuplicate) {
            ++skipped;
            continue;
        }

        Contact c;
        c.id = generateContactId();
        c.fullName = fullName;
        c.phoneNumber = phone;
        c.email = email;
        c.organization = org;
        c.address = address;
        c.category = category;
        c.createdAt = currentIsoTimestamp();
        c.updatedAt = c.createdAt;
        c.accessCount = 0;

        contacts_.push_back(c);
        exactSearch_.indexContact(c);
        smartSearch_.indexContact(c);
        recordOrdering_.indexContact(c);
        history_.recordAdded(c.id, "contact", c.fullName, c.createdAt);
        ++imported;
    }

    if (imported > 0) saveAll();
    JsonValue out = JsonValue::object();
    out.set("imported", imported);
    out.set("skipped", skipped);
    return {200, true, "Imported " + std::to_string(imported) + " contact(s), skipped " + std::to_string(skipped) + ".", out};
}

} // namespace smartindex
