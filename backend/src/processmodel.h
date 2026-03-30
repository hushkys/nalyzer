#ifndef PROCESSMODEL_H
#define PROCESSMODEL_H

#include <QAbstractTableModel>
#include <QJsonObject>
#include <QJsonArray>
#include <QTimer>
#include <QDateTime>

struct ProcessData {
    quint32 pid;
    QString name;
    QString path;
    quint32 threads;
    qint64 memoryUsage;
    double cpuUsage;
    QString status;
    QDateTime startTime;
    QString username;
};

class ProcessModel : public QAbstractTableModel
{
    Q_OBJECT
    Q_PROPERTY(int processCount READ processCount NOTIFY processCountChanged)
    Q_PROPERTY(qint64 totalMemoryUsage READ totalMemoryUsage NOTIFY totalMemoryUsageChanged)
    Q_PROPERTY(QString topProcess READ topProcess NOTIFY topProcessChanged)

public:
    explicit ProcessModel(QObject *parent = nullptr);

    // QAbstractTableModel interface
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    // Properties
    int processCount() const { return m_data.size(); }
    qint64 totalMemoryUsage() const;
    QString topProcess() const;
    QString formatMemory(qint64 bytes) const;

public slots:
    void updateProcesses(const QJsonArray &processes);
    void killProcess(quint32 pid);
    void refreshProcesses();

signals:
    void processCountChanged();
    void totalMemoryUsageChanged();
    void topProcessChanged();
    void processKilled(quint32 pid, bool success);

private:
    QList<ProcessData> m_data;
    qint64 m_totalMemoryUsage;
    QString m_topProcessName;
    
    void calculateTotals();
    
    enum Columns {
        ColumnPid,
        ColumnName,
        ColumnPath,
        ColumnThreads,
        ColumnMemory,
        ColumnCpu,
        ColumnStatus,
        ColumnStartTime,
        ColumnUsername,
        ColumnCount
    };
    
    enum Roles {
        PidRole = Qt::UserRole + 1,
        NameRole,
        PathRole,
        ThreadsRole,
        MemoryRole,
        CpuRole,
        StatusRole,
        StartTimeRole,
        UsernameRole,
        MemoryFormattedRole,
        CpuFormattedRole
    };
};

#endif // PROCESSMODEL_H
